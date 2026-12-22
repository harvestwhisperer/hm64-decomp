"""Nintendo VADPCM AIFC files: write a Sound to one, and read it back.

A valid IFF AIFC file with two non-standard APPL chunks. The chunks used:
  - FORM/AIFC envelope
  - COMM (validated when reading; the sample rate comes from the .inst file)
  - INST (default values, ignored when reading: HM64 stores nothing for it)
  - APPL `stoc` VADPCMCODES (codebook: order, npredictors, predictor table)
  - APPL `stoc` VADPCMLOOPS (optional loop)
  - SSND (the VADPCM byte stream)

References:
  - https://muffinlabs.com/aiff-1.3.pdf (AIFF/AIFC base format)
  - sm64 decomp tools/audio/vadpcm_enc.c (Nintendo's APPL chunks)
"""
import math
import struct
from pathlib import Path

from libhm64.audio.wavetable.container import Codebook, Loop, Sound


# ---- Writer ----------------------------------------------------------------

def _ieee_extended_80(value: float) -> bytes:
    """Encode a float as an 80-bit IEEE 754 extended-precision number (big-endian).

    Used by AIFC's COMM chunk for sample rate.
    """
    if value < 0:
        sign = 0x8000
        value = -value
    else:
        sign = 0
    if value == 0:
        return struct.pack(">HQ", sign, 0)
    mantissa, exponent = math.frexp(value)
    # IEEE 80-bit: 1-bit sign, 15-bit biased exponent (bias 0x3FFF),
    # 64-bit mantissa with explicit leading 1.
    biased_exp = exponent + 0x3FFE   # mantissa is in [0.5, 1) -> exp shifted by -1
    int_mantissa = int(mantissa * (1 << 64))
    return struct.pack(">HQ", sign | biased_exp, int_mantissa)


def _pascal_string(s: str) -> bytes:
    """Pascal string: 1 length byte + content + optional pad byte to even."""
    encoded = s.encode("ascii")
    out = bytes([len(encoded)]) + encoded
    if len(out) % 2 != 0:
        out += b"\x00"
    return out


def _chunk(tag: bytes, payload: bytes) -> bytes:
    """Wrap a payload as an IFF chunk: 4-byte tag + u32 BE size + payload + pad to even."""
    if len(tag) != 4:
        raise ValueError(f"chunk tag must be 4 bytes, got {tag!r}")
    out = tag + struct.pack(">I", len(payload)) + payload
    if len(payload) % 2 != 0:
        out += b"\x00"
    return out


def _build_comm_chunk(num_samples: int, sample_rate: int) -> bytes:
    """COMM chunk for VADPCM AIFC (compressed)."""
    payload = (
        struct.pack(">h", 1)                      # numChannels
        + struct.pack(">I", num_samples)          # numSampleFrames
        + struct.pack(">h", 16)                   # sampleSize (bits)
        + _ieee_extended_80(float(sample_rate))   # sampleRate (80-bit IEEE 754)
        + b"VAPC"                                  # compressionType
        + _pascal_string("VADPCM ~4-to-1")        # compressionName
    )
    return _chunk(b"COMM", payload)


def _build_inst_chunk() -> bytes:
    """Default INST chunk (HM64 doesn't store these per-instrument values)."""
    payload = (
        struct.pack(">b", 60)         # baseNote (middle C)
        + struct.pack(">b", 0)        # detune
        + struct.pack(">b", 0)        # lowNote
        + struct.pack(">b", 127)      # highNote
        + struct.pack(">b", 1)        # lowVelocity
        + struct.pack(">b", 127)      # highVelocity
        + struct.pack(">h", 0)        # gain
        # Sustain loop: playMode, beginLoop, endLoop (markers, 0 = none)
        + struct.pack(">h", 0) + struct.pack(">h", 0) + struct.pack(">h", 0)
        # Release loop
        + struct.pack(">h", 0) + struct.pack(">h", 0) + struct.pack(">h", 0)
    )
    return _chunk(b"INST", payload)


def _build_ssnd_chunk(adpcm_bytes: bytes) -> bytes:
    payload = struct.pack(">II", 0, 0) + adpcm_bytes
    return _chunk(b"SSND", payload)


def _build_vadpcmcodes_chunk(codebook: Codebook) -> bytes:
    """APPL stoc VADPCMCODES."""
    inner = (
        struct.pack(">H", 1)                       # version
        + struct.pack(">H", codebook.order)
        + struct.pack(">H", codebook.npredictors)
    )
    for s in codebook.predictors:
        inner += struct.pack(">h", s)
    payload = b"stoc" + _pascal_string("VADPCMCODES") + inner
    return _chunk(b"APPL", payload)


def _build_vadpcmloops_chunk(loop: Loop | None) -> bytes | None:
    if loop is None:
        return None
    inner = struct.pack(">HH", 1, 1)               # version, nloops
    inner += struct.pack(">III", loop.start, loop.end, loop.count)
    for s in loop.state:
        inner += struct.pack(">h", s)
    payload = b"stoc" + _pascal_string("VADPCMLOOPS") + inner
    return _chunk(b"APPL", payload)


def write_aifc(path: Path, sound: Sound, sample_rate: int) -> None:
    """Write a sound (ADPCM bytes + codebook + optional loop) as a Nintendo VADPCM AIFC."""
    # numSamples in AIFC is the post-decode sample count: 16 samples per 9-byte frame.
    n_frames = len(sound.adpcm_bytes) // 9
    num_samples = n_frames * 16

    chunks = [b"AIFC"]
    chunks.append(_build_comm_chunk(num_samples, sample_rate))
    chunks.append(_build_inst_chunk())
    chunks.append(_build_vadpcmcodes_chunk(sound.codebook))
    loops_chunk = _build_vadpcmloops_chunk(sound.loop)
    if loops_chunk is not None:
        chunks.append(loops_chunk)
    chunks.append(_build_ssnd_chunk(sound.adpcm_bytes))

    body = b"".join(chunks)
    form = _chunk(b"FORM", body)
    path.write_bytes(form)


# ---- Reader ----------------------------------------------------------------

class AifcParseError(Exception):
    pass


def _read_chunk_header(buf: bytes, pos: int) -> tuple[bytes, int, int]:
    if pos + 8 > len(buf):
        raise AifcParseError(f"chunk header truncated at {pos}")
    tag = buf[pos:pos+4]
    size = struct.unpack(">I", buf[pos+4:pos+8])[0]
    return tag, size, pos + 8


def _decode_ieee_extended_80(b: bytes) -> float:
    """Inverse of _ieee_extended_80."""
    if len(b) != 10:
        raise AifcParseError(f"expected 10-byte extended float, got {len(b)}")
    sign_exp = struct.unpack(">H", b[:2])[0]
    mantissa = struct.unpack(">Q", b[2:10])[0]
    sign = -1.0 if (sign_exp & 0x8000) else 1.0
    biased_exp = sign_exp & 0x7FFF
    if biased_exp == 0 and mantissa == 0:
        return 0.0
    exponent = biased_exp - 0x3FFE
    return sign * math.ldexp(mantissa / float(1 << 64), exponent)


def _read_pascal_string(buf: bytes, pos: int) -> tuple[str, int]:
    length = buf[pos]
    end = pos + 1 + length
    s = buf[pos+1:end].decode("ascii")
    # Pad to even.
    if (1 + length) % 2 != 0:
        end += 1
    return s, end


def _parse_comm(payload: bytes) -> tuple[int, int]:
    """Returns (num_samples, sample_rate). Validates VAPC compression type."""
    if len(payload) < 18:
        raise AifcParseError(f"COMM chunk too short: {len(payload)}")
    num_channels = struct.unpack(">h", payload[0:2])[0]
    if num_channels != 1:
        raise AifcParseError(f"expected mono, got {num_channels} channels")
    num_sample_frames = struct.unpack(">I", payload[2:6])[0]
    # sample_size = struct.unpack(">h", payload[6:8])[0]   # 16
    sample_rate = int(_decode_ieee_extended_80(payload[8:18]))
    if len(payload) < 22:
        raise AifcParseError("COMM missing AIFC compression fields")
    compression_type = payload[18:22]
    if compression_type != b"VAPC":
        raise AifcParseError(f"expected VAPC compression, got {compression_type!r}")
    return num_sample_frames, sample_rate


def _parse_appl_codes(inner: bytes) -> Codebook:
    if len(inner) < 6:
        raise AifcParseError(f"VADPCMCODES inner too short: {len(inner)}")
    version, order, npredictors = struct.unpack(">HHH", inner[:6])
    if version != 1:
        raise AifcParseError(f"unexpected VADPCMCODES version {version}")
    n_shorts = order * npredictors * 8
    expected_len = 6 + n_shorts * 2
    if len(inner) < expected_len:
        raise AifcParseError(
            f"VADPCMCODES truncated: got {len(inner)} bytes, need {expected_len}"
        )
    predictors = list(struct.unpack(f">{n_shorts}h", inner[6:6 + n_shorts * 2]))
    return Codebook(order=order, npredictors=npredictors, predictors=predictors)


def _parse_appl_loops(inner: bytes) -> Loop | None:
    if len(inner) < 4:
        raise AifcParseError(f"VADPCMLOOPS inner too short: {len(inner)}")
    version, nloops = struct.unpack(">HH", inner[:4])
    if version != 1:
        raise AifcParseError(f"unexpected VADPCMLOOPS version {version}")
    if nloops == 0:
        return None
    if nloops != 1:
        raise AifcParseError(f"only 1 loop supported, got {nloops}")
    expected_len = 4 + 12 + 32
    if len(inner) < expected_len:
        raise AifcParseError(f"VADPCMLOOPS truncated: {len(inner)} < {expected_len}")
    start, end, count = struct.unpack(">III", inner[4:16])
    state = list(struct.unpack(">16h", inner[16:48]))
    return Loop(start=start, end=end, count=count, state=state)


def _parse_appl(payload: bytes) -> tuple[str, bytes]:
    """Returns (subtype name, inner payload). Skips `stoc` prefix + pascal string."""
    if len(payload) < 4 or payload[:4] != b"stoc":
        raise AifcParseError(f"expected APPL stoc, got {payload[:4]!r}")
    name, inner_start = _read_pascal_string(payload, 4)
    return name, payload[inner_start:]


def parse(buf: bytes) -> Sound:
    """Parse AIFC bytes into a Sound (codebook + optional loop + adpcm bytes)."""
    if len(buf) < 12:
        raise AifcParseError("file too short for FORM header")
    if buf[:4] != b"FORM":
        raise AifcParseError(f"expected FORM, got {buf[:4]!r}")
    form_size = struct.unpack(">I", buf[4:8])[0]
    if buf[8:12] != b"AIFC":
        raise AifcParseError(f"expected AIFC, got {buf[8:12]!r}")

    pos = 12
    end = 8 + form_size
    codebook: Codebook | None = None
    loop: Loop | None = None
    adpcm_bytes: bytes | None = None

    while pos < end:
        tag, size, payload_start = _read_chunk_header(buf, pos)
        payload = buf[payload_start:payload_start + size]
        # Advance past payload + odd-size pad byte.
        pos = payload_start + size + (size % 2)

        if tag == b"COMM":
            _parse_comm(payload)
        elif tag == b"INST":
            pass  # ignored; HM64 has no per-instrument values
        elif tag == b"APPL":
            name, inner = _parse_appl(payload)
            if name == "VADPCMCODES":
                codebook = _parse_appl_codes(inner)
            elif name == "VADPCMLOOPS":
                loop = _parse_appl_loops(inner)
            else:
                raise AifcParseError(f"unknown APPL subtype {name!r}")
        elif tag == b"SSND":
            if len(payload) < 8:
                raise AifcParseError("SSND payload too short")
            offset = struct.unpack(">I", payload[0:4])[0]
            # block_size at [4:8] ignored
            adpcm_bytes = bytes(payload[8 + offset:])
        else:
            raise AifcParseError(f"unknown chunk tag {tag!r}")

    if codebook is None:
        raise AifcParseError("missing VADPCMCODES chunk")
    if adpcm_bytes is None:
        raise AifcParseError("missing SSND chunk")

    return Sound(adpcm_bytes=adpcm_bytes, codebook=codebook, loop=loop)


def read_aifc(path: Path) -> Sound:
    """Read a file written by write_aifc."""
    return parse(Path(path).read_bytes())
