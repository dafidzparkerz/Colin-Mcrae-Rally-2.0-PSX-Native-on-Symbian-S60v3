/* Colin McRae Rally 2.0: the game's own routines that turn the triangles of the world (80018aa8 with light at the corners, 80016964 without) and of the cars (80019090) into drawing commands, written anew.
   The console turned three points for every triangle, though neighbours share theirs, and most triangles are not seen in the end. Here a point is turned once for each model. What comes out is the same,
   byte for byte: CHECKN=1 on the PC does everything both ways and compares. Included by engine/src/gte.c */
typedef struct { u32 xy; u16 z, st; } Vx;                               /* st: number of the model, and below it two flags: put right to the left or right, up or down */
typedef struct { u32 xy; u16 z, st; u32 rgb; u16 uv, lit; } Vc;
static NOSAVE Vx s_vx[1024]; static NOSAVE Vc s_vc[1024]; static NOSAVE u32 s_vgen; NOSAVED int g_natOff; extern int g_lite;
static u32 newModel(void) { u32 i; s_vgen += 4; if (s_vgen & ~0xffffu || !s_vgen) { for (i = 0; i < 1024; i++) s_vx[i].st = s_vc[i].st = s_vc[i].lit = 0; s_vgen = 4; } return s_vgen; }
/* one point: as in RTPT */
GI u32 turn(const u32 *c, u32 vxy, int vz, u32 *flag) { int i1 = row12(c[5], c[0], vxy, (short)c[1], vz), i2 = row12(c[6], c[1] >> 16 | c[2] << 16, vxy, (int)c[2] >> 16, vz), sx, sy; u32 d = row12(c[7], c[3], vxy, (short)c[4], vz), f = 0, h, hh = c[26] & 0xffff;
	if (ODD((((u32)i1 + 0x8000) | ((u32)i2 + 0x8000) | d | d << 1) >> 16)) { i1 = SAT(i1); i2 = SAT(i2); if (d & ~0xffff) d = (int)d < 0 ? 0 : 0xffff; }
	if (ODD(hh >= d * 2)) h = 0x1ffff; else { u32 sh = __builtin_clz(d) - 16, r1 = d << sh, r2 = s_divt[(r1 - 0x8000 + 0x40) >> 7] + 0x101, r3 = (0x80 - r2 * r1) << 7 >> 15, n = (r2 * r3 + 0x80) >> 8; h = (u32)(((unsigned long long)n * (hh << sh) + 0x8000) >> 16); if (h > 0x1ffff) h = 0x1ffff; }
	sx = smlaw((int)c[24] >> 16, h, i1); sy = smlaw((int)c[25] >> 16, h, i2);
	if (ODD(((u32)(sx + 0x400) | (u32)(sy + 0x400)) >> 11)) { if (sx > 0x3ff || sx < -0x400) { sx = sx < 0 ? -0x400 : 0x3ff; f = 2; } if (sy > 0x3ff || sy < -0x400) { sy = sy < 0 ? -0x400 : 0x3ff; f |= 1; } }
	*flag = f; D[19] = d; return (sx & 0xffff) | (u32)sy << 16; }
static NOI void vxTurn(Vx *o, const u32 *p, u32 gen) { u32 f; o->xy = turn(C, p[0], (short)p[1], &f); o->z = D[19]; o->st = gen | f; }
static NOI void vcTurn(Vc *o, const u32 *p, u32 gen) { u32 f; o->xy = turn(C, p[0], (short)p[1], &f); o->z = D[19]; o->st = gen | f; }
/* the light at one point, as in NCCT, and the place in the picture of the surroundings that the body mirrors */
static NOI void vcLit(Vc *o, const u8 *p, u32 rgbc, u32 gen, int mir) { u32 xy = *(const w32 *)(p + 8); int z = *(const short *)(p + 6), x, y; const u32 *c = C; int r, g, b;
	if (mir) { u32 k = L32(0x80019088u); int u = (int)(row(c[0], xy, (short)c[1], z) >> 12), v = (int)(row(c[1] >> 16 | c[2] << 16, xy, (int)c[2] >> 16, z) >> 12); u = SAT(u); v = SAT(v); v = v < 0 ? v >> 2 : 0; o->uv = ((((u >> 2) + 8192) >> 7) + (k & 255) + 4 & 255) | ((((v + 8192) >> 7) + (k >> 8) + 4) & 255) << 8; }
	{ s64 p1 = row(c[8], xy, (short)c[9], z), q = row(c[9] >> 16 | c[10] << 16, xy, (int)c[10] >> 16, z), s = row(c[11], xy, (short)c[12], z); x = (int)(p1 >> 12); y = (int)(q >> 12); z = (int)(s >> 12); } x = IR0(x); y = IR0(y); z = IR0(z); xy = x | y << 16;
	r = (int)((row(c[16], xy, (short)c[17], z) + ((s64)(int)c[13] << 12)) >> 12); g = (int)((row(c[17] >> 16 | c[18] << 16, xy, (int)c[18] >> 16, z) + ((s64)(int)c[14] << 12)) >> 12); b = (int)((row(c[19], xy, (short)c[20], z) + ((s64)(int)c[15] << 12)) >> 12);
	r = (int)(rgbc & 255) * IR0(r) >> 12; g = (int)(rgbc >> 8 & 255) * IR0(g) >> 12; b = (int)(rgbc >> 16 & 255) * IR0(b) >> 12; o->rgb = (r > 255 ? 255 : r) | (g > 255 ? 255 : g) << 8 | (b > 255 ? 255 : b) << 16 | (rgbc & 0xff000000u); o->lit = gen; }
#define PW(a) ((w32 *)PM(a))
GI int clip3(u32 a, u32 b, u32 d) { int x0 = (short)a, y0 = (int)a >> 16, x1 = (short)b, y1 = (int)b >> 16, x2 = (short)d, y2 = (int)d >> 16; return x0 * (y1 - y2) + x1 * (y2 - y0) + x2 * (y0 - y1); }
void f_80018aa8(Cpu *), f_80016964(Cpu *), f_80019090(Cpu *), f_8001872c(Cpu *), f_800175fc(Cpu *);
#ifdef PCTEST                                                           /* what the translated routines leave below the stack, so that the whole memory can be compared */
static void below(Cpu *c, u32 sp, int n) { static const u8 r[11] = { 31, 30, 28, 16, 17, 18, 19, 20, 21, 22, 23 }; int i; for (i = 0; i < 11; i++) S32(sp + i * 4, c->r[r[i]]); if (n > 11) S32(sp + 48, c->r[7]); }
#else
#define below(c, sp, n)
#endif
GI void world(Cpu *c, int gt) {
	u32 m = c->r[4], ot = L32(0x8001019cu), r9 = L32(0x80010008u), mask = L32(0x800101a0u), tex = c->r[6], lay = c->r[5], lay2 = c->r[7], gen, n = L16(m), two = L8(m + 2) & 1, vb = L32(m + 8), tb = L32(m + 4), col, fm, near_, far_, mid, k1, k2, sh = L8(0x800101a4u) & 31, sp = c->r[29] - (gt ? 48 : 52);
	int blez, deep; const w32 *p; const u8 *v; w32 *o, *otp;
	near_ = L32(0x80049d40u) << 2; far_ = L32(0x80049d48u) << 2; mid = L32(0x80049d4cu) << 2; fm = L16(gt ? 0x80018c4cu : 0x80016b10u);
	k1 = L16(gt ? 0x80018c70u : 0x80016b34u); k2 = k1 + L16(gt ? 0x80018c90u : 0x80016b54u);
	below(c, sp, gt ? 11 : 12); if (!n) return; if (gt) S32(sp + 44, two); else S32(sp + 44, two);
	blez = L32(gt ? 0x80018c5cu : 0x80016b20u) >> 26 == 6; col = (L16(gt ? 0x80018f5cu : 0x80016d48u) << 16) + L16S(gt ? 0x80018f60u : 0x80016d4cu); deep = L16S(gt ? 0x80019028u : 0x80016dc0u); c->r[29] = sp; g_gte.c[29] = 0x555;
	gen = newModel(); fm = fm >> 13; p = PW(tb); v = PM(vb); otp = PW(ot); o = PW(r9);
	for (; (int)n > 0; n--, p += 4) { u32 t = p[3], q, s, w, u; Vx *a = s_vx + (t & 1023), *b = s_vx + (t >> 10 & 1023), *d = s_vx + (t >> 20 & 1023);
		if ((a->st ^ gen) > 3) vxTurn(a, (const u32 *)(v + (a - s_vx) * 8), gen); if ((b->st ^ gen) > 3) vxTurn(b, (const u32 *)(v + (b - s_vx) * 8), gen); if ((d->st ^ gen) > 3) vxTurn(d, (const u32 *)(v + (d - s_vx) * 8), gen);
		if ((a->xy + k1) & (b->xy + k1) & (d->xy + k1) & 0x8000) continue; if (!(((a->xy + k2) | (b->xy + k2) | (d->xy + k2)) & 0x8000)) continue;
		s = (u32)(a->z + b->z + d->z) * 0x555 >> 12; if ((int)(s - near_) < 0 || (int)(far_ - s) < 0) continue;
		if (!((a->st | b->st | d->st) & fm & 3) && !two) { int k = clip3(a->xy, b->xy, d->xy); if (blez ? k <= 0 : k >= 0) continue; }
		q = (((int)s < (int)mid ? lay2 : lay) + (s >> sh)) & mask; t = p[0]; w = *PW(tex + (t >> 24) * 4); u = p[1]; r9 = 0x80000000u | (u32)((u8 *)o - g_ram);
		o[2] = a->xy; if (gt) { o[5] = b->xy; o[8] = d->xy; o[1] = (t & 255) * 0x10101u + col; o[4] = (t >> 8 & 255) * 0x10101u + col; o[7] = (t >> 16 & 255) * 0x10101u + col; o[9] = p[2]; o[6] = w << 16 | u >> 16; }
		else { o[4] = b->xy; o[6] = d->xy; o[1] = (t & 0xffffff) + col; o[7] = p[2]; o[5] = w << 16 | u >> 16; }
		o[3] = (w & 0xffff0000u) | (u & 0xffff); o[0] = (otp[q] & 0xffffff) | (gt ? 0x9000000u : 0x7000000u); otp[q] = r9 & 0xffffff; o += gt ? 10 : 8;
		if (ODD((int)(s >> 2) + deep < 0)) { u32 i = p[7], *z = c->r, k, was[16]; for (k = 0; k < 16; k++) was[k] = z[16 + k]; const u32 *e = (const u32 *)(v + (i & 1023) * 8), *g = (const u32 *)(v + (i >> 10 & 1023) * 8);          /* near: cut into smaller ones, by the game's own routine */
			D[12] = a->xy; D[13] = b->xy; D[14] = d->xy; D[17] = a->z; D[18] = b->z; D[19] = d->z; D[7] = s; D[0] = e[0]; D[1] = (short)e[1]; D[2] = g[0]; D[3] = (short)g[1];
			z[2] = i; z[3] = vb; z[8] = tb + (u32)((const u8 *)p - (const u8 *)PW(tb)); z[9] = r9 + (gt ? 40 : 32); z[10] = n; z[11] = mask; z[12] = L8S(0x800101a4u); z[13] = ot; z[14] = 0xffffff; z[15] = gt ? 0x9000000u : 0x7000000u;
			z[21] = near_; z[22] = L32(0x80049d44u) << 2; z[23] = far_; z[24] = L8S(0x800101a5u); z[25] = 0x8005677cu; z[28] = p[3]; z[30] = mid; z[31] = gt ? 0x8001903cu : 0x80016dd4u; if (!gt) z[7] = 0;
			if (gt) f_8001872c(c); else f_800175fc(c); o = PW(z[9]); for (k = 0; k < 16; k++) z[16 + k] = was[k]; z[7] = lay2; }
	}
	S32(0x80010008u, 0x80000000u | (u32)((u8 *)o - g_ram)); c->r[29] = sp + (gt ? 48 : 52); }
/* with the ordinary place of the picture's middle, and no fog as near as anything is drawn */
static int plain(int add) { if ((C[24] | C[25]) & 0xffff || (L16(0x80018c4cu) | L16(0x80016b10u)) & ~0x6000u) return 0; return add > 9999 || (int)((L32(0x80049d48u) - L32(0x80049d44u)) << 2) + add < 0; }
static NOI void world1(Cpu *c) { world(c, 1); }
static NOI void world0(Cpu *c) { world(c, 0); }
static NOI void body(Cpu *c) { u32 m = c->r[4], r9 = L32(0x80010008u), ot = L32(0x8001019cu), mask = L32(0x800101a0u), tex = c->r[6], lay = c->r[5], vb = L32(m + 8), tb = L32(m + 4), n = L16(m + 2), k = L8(m + 12), one = k & 1, rgbc = k & 8 ? 0x36ffffff : 0x34ffffff, near_ = L32(0x80049d40u) << 2, far_ = L32(0x80049d48u) << 2, sh = L8(0x800101a4u) & 31, gen, mp, sp = c->r[29] - 44, ia = 0, ib = 0, id = 0;
	int mir = g_lite ? 0 : (int)(L8(0x8001908cu) >> 4), blez = L32(0x80019234u) >> 26 == 6; const w32 *p; const u8 *v; w32 *o, *otp; below(c, sp, 11); if (!n) return;
	gen = newModel(); p = PW(tb); v = PM(vb); otp = PW(ot); o = PW(r9); mp = L32(0x80019084u);
	for (; (int)n > 0; n--, p += 3) { u32 t = p[2], q, s, w, u; Vc *a, *b, *d; int mm; ia = t & 1023; ib = t >> 10 & 1023; id = t >> 20 & 1023; a = s_vc + ia; b = s_vc + ib; d = s_vc + id;
		if ((a->st ^ gen) > 3) vcTurn(a, (const u32 *)(v + ia * 4), gen); if ((b->st ^ gen) > 3) vcTurn(b, (const u32 *)(v + ib * 4), gen); if ((d->st ^ gen) > 3) vcTurn(d, (const u32 *)(v + id * 4), gen);
		if (!one) { int e = clip3(a->xy, b->xy, d->xy); if (blez ? e <= 0 : e >= 0) continue; }
		s = (u32)(a->z + b->z + d->z) * (short)C[29] >> 12; if (s > 0xffff) s = 0xffff; if ((int)(s - near_) < 0 || (int)(far_ - s) < 0) continue;
		mm = mir && (int)t < 0; if (a->lit != (gen | mm) && a->lit != (gen | 1)) vcLit(a, v + ia * 4, rgbc, gen | mm, mm); if (b->lit != (gen | mm) && b->lit != (gen | 1)) vcLit(b, v + ib * 4, rgbc, gen | mm, mm); if (d->lit != (gen | mm) && d->lit != (gen | 1)) vcLit(d, v + id * 4, rgbc, gen | mm, mm);
		q = ((s >> sh) + lay) & mask; r9 = (u32)((u8 *)o - g_ram); t = p[0]; u = p[1]; w = *PW(tex + (u32)((int)u >> 16) * 4);
		o[1] = a->rgb; o[2] = a->xy; o[3] = (w & 0xffff0000u) | (t & 0xffff); o[4] = b->rgb; o[5] = b->xy; o[6] = w << 16 | t >> 16; o[7] = d->rgb; o[8] = d->xy; o[9] = u;
		if (mm) { o[10] = (otp[q] & 0xffffff) | 0x9000000; o[0] = ((r9 + 40) & 0xffffff) | 0x9000000; o[11] = (u32)mir * (a->rgb >> 4 & 0xf0f0f) | 0x36000000; o[12] = a->xy; o[13] = (mp & 0xffff0000u) | a->uv; o[14] = (u32)mir * (b->rgb >> 4 & 0xf0f0f) | 0x36000000; o[15] = b->xy; o[16] = mp << 16 | b->uv; o[17] = (u32)mir * (d->rgb >> 4 & 0xf0f0f) | 0x36000000; o[18] = d->xy; o[19] = d->uv; }
		else o[0] = (otp[q] & 0xffffff) | 0x9000000;
		otp[q] = r9 & 0xffffff; o += mm ? 20 : 10; }
#ifdef PCTEST
	{ u32 t = p[2], q = vb + (t & 1023) * 4, w = vb + (t >> 10 & 1023) * 4; S32(sp - 4, q); S32(sp - 8, w); S32(sp - 12, vb + id * 4); S32(sp - 16, q); S32(sp - 20, w); S32(sp - 24, one); }
#endif
	S32(0x80010008u, 0x80000000u | (u32)((u8 *)o - g_ram)); }
#ifdef PCTEST
int g_checkW, g_natCheck, g_natN, g_natBad; void *memcpy(void *, const void *, unsigned); 
static void both(Cpu *c, void (*a)(Cpu *), void (*b)(Cpu *), u32 id) { static NOSAVE u8 was[0x200000], got[0x200000]; Cpu r = *c, g; GteRegs e = g_gte; u32 i, sp = c->r[29] & 0x1fffff, bad = 0; memcpy(was, g_ram, 0x200000); a(c); memcpy(got, g_ram, 0x200000); g = *c; memcpy(g_ram, was, 0x200000); *c = r; g_gte = e; b(c); g_natN++;
	for (i = 0; i < 0x200000 && bad < 3; i += 4) if (*(u32 *)(got + i) != *(u32 *)(g_ram + i)) { if (i < sp && i > sp - 0x200) continue; bad++; if (g_natBad < 40) hle_log("native %x: at %x %x, was %x\n", id, i, *(u32 *)(got + i), *(u32 *)(g_ram + i)); }
	for (i = 16; i < 31; i++) if (i != 24 && i != 25 && i != 26 && i != 27 && g.r[i] != c->r[i]) { bad++; if (g_natBad < 40) hle_log("native %x: r%d %x, was %x\n", id, i, g.r[i], c->r[i]); } g_natBad += bad != 0; }
#define NAT(a, w, add) void h_##a(Cpu *c) { if (g_natOff || (g_natCheck && g_lite) || !plain(add)) f_##a(c); else if (g_natCheck) both(c, w, f_##a, 0x##a); else w(c); }
#else
#define NAT(a, w, add) void h_##a(Cpu *c) { if (!plain(add)) f_##a(c); else w(c); }
#endif
NAT(80018aa8, world1, 1024) NAT(80016964, world0, 2048) NAT(80019090, body, 10000)
/* for tools/rec.py: HW(80018aa8) HW(80016964) HW(80019090) */
