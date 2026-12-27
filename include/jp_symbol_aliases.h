#ifndef _JP_SYMBOL_ALIASES_H_
#define _JP_SYMBOL_ALIASES_H_

/* JP symbol aliases.
 *
 * Several address-named symbols (func_<addr>, D_<addr>) sit at different
 * virtual addresses in the JP build than in US.  To keep the shared C sources
 * free of #ifdef noise, the sources use the US name throughout and this header
 * -- included only when building JP, via common.h -- remaps each US name to
 * its JP counterpart before compilation.
 *
 * Only symbols whose surrounding code is otherwise byte-identical between
 * regions belong here.  Genuine code differences must still use explicit
 * #ifdef _JP / #else blocks.
 */

/* src/mainproc.c */
#define D_801C3B68    D_801C4008
#define D_80237408    D_80237898

/* src/mainLoop.c */
#define D_80204B38    D_80204FC8
#define D_80222730    D_80222BC0
#define D_80237A04    D_80237E94
#define func_8004DEC8 func_8004DE08
#define func_8004DF00 func_8004DE40
#define func_800293B8 func_80029308
#define func_8002620C func_800261BC
#define func_80026220 func_800261D0

/* src/system/sceneGraph.c */
#define D_80189135    D_801895D5
#define func_80029294 func_800291E4

/* src/system/graphic.c */

/* src/system/sprite.c */
#define D_8011ECC0 D_8011F170
#define D_8011ECC8 D_8011F178
#define D_8011ECD0 D_8011F180
#define D_8011ECD8 D_8011F188
#define D_8011ECE0 D_8011F190
#define D_8011ED00 D_8011F1B0
#define D_8011ED08 D_8011F1B8
#define D_8011ED10 D_8011F1C0
#define D_8011ED18 D_8011F1C8
#define D_8011ED20 D_8011F1D0
#define D_8011ED28 D_8011F1D8
#define D_8011ED30 D_8011F1E0

/* src/system/globalSprites.c */

/* src/system/map.c */
#define func_80037350_US func_800372A0 
#define func_80038514    func_80038464 

/* src/system/audio.c  */
#define func_8003D4E4    func_8003D434
#define func_8003D570    func_8003D4C0

/* src/system/flags.c */
#define func_8004DEE4 func_8004DE24
#define D_80181B8C    D_8018202C

/* src/system/dialogue.c */

/* src/system/controller.c  */

/* src/game/initialize.c */
#define func_800657B4 func_800654B8
#define func_800657C4 func_800654C8

/* src/game/initialize.c */
#define D_80170268 D_80170708
#define D_8017044B D_801708E6
#define D_801806C8 D_80180B68
#define D_80180712 D_80180BB2
#define D_801890D8 D_80189578
#define D_80189A48 D_80189EE8
#define D_801C3B64 D_801C4004
#define D_801C4214 D_801C46B4
#define D_801FB5C4 D_801FBA54
#define D_801FC156 D_801FC5E6
#define D_80204B3C D_80204FCC

/* src/game/gameStart.c */
#define func_8004DFF8 func_8004DECC
#define func_8004E154 func_8004DED4
#define D_8016FB00    D_8016FFA0

/* src/system/cutscene.c */
#define D_80113558    D_801134C8

/* src/game/levelInteractions.c */

/* src/game/transition.c */
#define D_801FB686 D_801FBB16
#define D_80182D8C D_8018322C
#define D_8018A062 D_8018A502
#define D_80237A20 D_80237EB0

/* src/system/message.c */
#define D_8011EE98    D_8011F348
#define D_8011EEA0    D_8011F350
#define D_8011EEA8    D_8011F358
#define D_8011EEB0    D_8011F360
#define D_8011EEB8    D_8011F368
#define D_8011EEC0    D_8011F370

/* src/game/cutscenes.c */
#define func_800657BC func_800654C0
#define D_801C3F4C D_801C43EC
#define D_80237A00 D_80237E90

/* src/game/overlayScreens.c */
#define D_80121D74 D_80122224
#define D_80121E34 D_801222E4
#define D_801221CC D_8012267C
#define D_801C3F3C D_801C43DC
#define D_801C3F40 D_801C43E0
#define D_8016FFF0 D_80170490
#define D_8016FFF4 D_80170494

/* src/game/gameStatus.c (folded into game.c via #include) */
#define func_800657AC func_800654B0

#endif
