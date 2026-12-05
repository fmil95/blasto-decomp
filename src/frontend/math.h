#ifndef MATH_H
#define MATH_H

/*
 * math.c: vector, matrix and trigonometry helpers built on libgte.
 */

#include "frontend.h"

/* ---- small .bss (COMMON) ------------------------------------------------ */
/* Camera direction, cached per frame by func_8005B654. */
extern s32 D_80083B90;
extern s32 D_80083B94;
extern s32 D_80083B98;

/* ---- defined by the data blobs ------------------------------------------ */
extern MATRIX D_801BB590;
extern s8 D_801BC5C8[]; /* cosine table (func_8005C0B0) */

s32 func_8005B4EC(s32 x, s32 y, s32 z);
s32 func_8005B618(void);
void func_8005B654(s32 *x, s32 *z);
s32 func_8005B744(SVECTOR *v, s16 nearest);
void func_8005B7DC(SVECTOR *v);
void func_8005B7FC(POLY_FT4 *p, s32 w, s32 h);
s32 func_8005B840(POLY_FT4 *p, SVECTOR *v, s16 nearest);
s32 func_8005B904(POLY_G4 *p, SVECTOR *v, s16 nearest);
s32 func_8005B9C8(POLY_FT3 *p, SVECTOR *v, s16 nearest);
s32 func_8005BA6C(VECTOR *v);
s32 func_8005BAA8(VECTOR *v);
s32 func_8005BAFC(void);
s32 func_8005BB44(VECTOR *v, VECTOR *out);
s32 func_8005BBF8(VECTOR *v, s32 len);
void func_8005BCD0(VECTOR *a, VECTOR *b, VECTOR *out);
s32 func_8005BD10(VECTOR *a, VECTOR *b, VECTOR *out, s32 len);
s32 func_8005BD50(s32 *pos, SVECTOR *ofs, s32 *sxy);
s32 func_8005BE6C(void);
s32 func_8005BE98(void);
s32 func_8005BEC8(void);
s32 func_8005BF08(void);
s32 func_8005BF80(void);
s32 func_8005C084(void);
void func_8005C0B0(void);
u8 func_8005C100(s16 a);

#endif /* MATH_H */
