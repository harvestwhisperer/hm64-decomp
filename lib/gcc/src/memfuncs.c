/*
 * Modern GCC may emit calls to memcpy, memmove, memset and memcmp in any code it
 * compiles, even with -ffreestanding. libultra only has memcpy (libc/string.c), so
 * the others are here. Only linked when building with MODERN_GCC=1.
 */

typedef __SIZE_TYPE__ size_t;

extern void bzero(void* ptr, int length);
extern void bcopy(const void* src, void* dst, int length);

void* memset(void* ptr, int value, size_t length) {

    unsigned char* p = ptr;

    if ((unsigned char)value == 0) {
        bzero(ptr, length);
        return ptr;
    }

    while (length--) {
        *p++ = value;
    }

    return ptr;

}

/* bcopy handles overlapping buffers */
void* memmove(void* dst, const void* src, size_t length) {
    bcopy(src, dst, length);
    return dst;
}

int memcmp(const void* a, const void* b, size_t length) {

    const unsigned char* p = a;
    const unsigned char* q = b;

    for (; length != 0; length--, p++, q++) {
        if (*p != *q) {
            return *p - *q;
        }
    }

    return 0;

}
