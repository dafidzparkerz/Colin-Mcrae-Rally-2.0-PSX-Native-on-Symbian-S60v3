/* Colin McRae Rally 2.0 (USA, SLUS-01222) */
/* The films. a0 name, a1 number of pictures, a2 from which picture on a key ends it, a3 volume in percent */
void f_8002c758(C *); extern int g_optAuto; extern int g_optFilm; int film_play(int h, int lba, int secs, int last, int y); void f_80024b18(C *);
void h_film(C *c) { char n[80]; const char *p = (const char *)P(A0); int i, z = 0, lba, last = A1 - 10, vol = A3; u16 v = g_spureg[0xd8], w = g_spureg[0xd9], a = g_spureg[0xd5];
	for (i = 0; p[i] && i < 70; i++) n[i] = p[i] >= 'a' && p[i] <= 'z' ? p[i] - 32 : p[i]; n[i++] = ';'; n[i++] = '1'; n[i] = 0;
	A0 = 0; f_80024b18(c); V0 = 0; lba = isoFind(n, &z); hle_log("film %s at %d\n", (u32)n, lba); if (!g_optFilm || !lba) return;
	cd_pause(); rd_stop(); quiet(); g_spureg[0xd8] = g_spureg[0xd9] = 0x3fff * vol / 100; g_spureg[0xd5] |= 1; { static NOSAVE u8 b[2352]; int h = d_read(lba * 2352, b, 2352) == 2352 ? b[24 + 18] | b[24 + 19] << 8 : 240; film_play(s_disc, lba, z >> 11, last, h > 100 && h < 240 ? (240 - h) / 2 : 0); } g_spureg[0xd8] = v; g_spureg[0xd9] = w; g_spureg[0xd5] = a; s_seen = s_vb; { RECT r = { 0, 0, 640, 512 }; ClearImage(&r, 0, 0, 0); } }
/* A step of the game takes 2 blanks (800499f8), and it does the same whether it comes in time or not: a slow machine made it slow. A step that comes too late is not drawn, at most SKIPS in a row.
   With Frame Skip off every picture is drawn and the game gets slower instead, as on the console */
#define BLANKS 0x800499f8u
#define NEXT 0x800499f0u
#define SCREEN L32(0x80049a00u)                                         /* +2 which half, +4 width, +6 height; two halves of 207c bytes: +60 DRAWENV, +bc DISPENV, +d0 ordering table */
NOSAVED int g_tFull; static int s_skRow; enum { SKIPS = 3 };
static void step(int k) { int late = pace(k, 8); s_skNow = g_tHollow ? !s_skNow : late && s_vb > s_seen + 1 && g_optSkip && s_skRow < SKIPS;        /* one blank late is no reason yet: the next steps may make up for it. Leaving one out at once made the game wait afterwards (3-4% of the time) */
	 s_skRow = s_skNow ? s_skRow + 1 : 0; g_steps++; g_skipped += s_skNow; wantState(); if (!in_irq) pad_step(); }
H(VSync) { V0 = VSync(A0); }
/* 80024c28, 80024fac: the end of a picture. The console waited here, showed the picture drawn before and began to draw this one. Here this one is drawn and shown, and then comes the wait */
/* 3D Reso AUTO: a smaller picture only where even with a few pictures left out it would not run well (ROOM is a third more than a picture's time) */
enum { ROOM = 44000 }; void gpu_pace(int, int); static NOSAVE u64 s_t0;
#ifdef PHONE
static void told(void) { static NOSAVE int n; if (++n < 1800) return; n = 0; hle_log("disc: %d KB unpacked in %d ms; 3D %d x %d\n", s_dskN >> 10, s_dskUs / 1000, g_optW, g_optH); s_dskN = 0; s_dskUs = 0; }
#else
#define told()
#endif
/* Detail LIGHT (g_light): in a rally the console's own settings for two players, who had to share the machine: things are drawn up to 80 steps away instead of 150. And the cars do not mirror the sky (every mirroring triangle was drawn twice) */
NOSAVED int g_light = 1; extern int g_lite; static int game_where(void);
#define FAR2 0x500000
HW(8002c758) { if (g_lite && (s32)A0 > FAR2) A0 = FAR2; f_8002c758(c); }
static void frame(C *c, void (*f)(C *)) { u32 k = L32(BLANKS); if (k < 1 || k > 6) k = 1; hle_poll(); g_lite = g_light && game_where() == 5; S32(NEXT, s_vb - 8); g_lowWorld = 1; gpu_low(L16(SCREEN + 4) == 512); gpu_lowList(L16(SCREEN + 4) == 512 ? HP(SCREEN + (L16(SCREEN + 2) & 1) * 0x207c + 0xd0) : 0); f(c); gpu_lowList(0); gpu_low(0); if (!s_skNow && !g_noDraw) gpu_showDrawn();
	if (g_optAuto && s_t0 && !s_skNow && L16(SCREEN + 4) == 512) gpu_pace((int)(plat_us() - s_t0), ROOM);
	step(k); told(); s_t0 = g_optAuto ? plat_us() : 0; }
void f_80024c28(C *), f_80024fac(C *), f_8002c478(C *);
HW(80024c28) { frame(c, f_80024c28); } HW(80024fac) { frame(c, f_80024fac); }
#ifdef PCTEST
void otCount(u32);
#else
#define otCount(a)
#endif
H(DrawOTag) { if (g_noDraw) return; otCount(A0); s_skipDraw = s_skNow; DrawOTag(HP(A0)); s_skipDraw = 0; }
H(PutDispEnv) { extern int s_noShow; s_noShow = 1; PutDispEnv(HP(A0)); s_noShow = 0; V0 = A0; }      /* shown by frame() */
/* 8002c478 puts the polygons of the world together: not for a picture nobody sees */
/* Two queues of triangles wait there to be drawn, the shadows among them. Left as they were, the next picture had the old shadows, and no room for all of the new ones: they flickered */
HW(8002c478) { if (s_skNow && !g_tFull) { S16(0x80049d70u, 0); S16(0x8004b390u, 0); V0 = 1; return; } f_8002c478(c); }
static int game_where(void) { return s_ov[0] < 0 ? 0 : s_ov[0]; }        /* 1 BOOT, 2 INTRO, 3 SETUP, 4 FRONTEND, 5 GAME */
static void game_sizes(void) { }
static void game_start(void) { }
#ifndef PHONE
static int game_film(const char *n) { (void)n; return 0; }
#endif
const char *game_place(int l) { static const char *const n[6] = { "Start", "Start", "Film", "Service", "Menu", "Rally" }; return n[l > 0 && l < 6 ? l : 0]; }
