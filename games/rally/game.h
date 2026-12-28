/* Colin McRae Rally 2.0: what differs from the engine's usual ways. Values not given here: engine/src/defaults.h */
#ifndef GAME_H
#define GAME_H
#define HWBASE 0x4000
#define CDX                             /* the drive with its callbacks: engine/any/cdx.c */
#define GAME_RCNT
#define GAME_VSYNC
#define GAME_DRAW
#define GPU_LOWW 512                    /* the rally is 512 x 240: drawn at once as wide as the phone's screen */
#define FILM_SECS 5                     /* films: 30 pictures a second */
#define FILM_PAGE 256
#define FILM_WIPE 1
#define FILM_SKIP (PAD_START | PAD_X)
#define GAME_GTE "gte_rally.c"
#include "defaults.h"
#endif
