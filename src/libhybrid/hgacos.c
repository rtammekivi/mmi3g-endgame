extern unsigned hgFloatMulAdd(unsigned a, unsigned b, unsigned c) __asm__("FUN_00041ed0");
extern unsigned hgFloatAdd(unsigned a, unsigned b) __asm__("FUN_00041d14");
extern unsigned hgFloatMul(unsigned a, unsigned b) __asm__("FUN_00041e54");
extern unsigned hgFloatSquare(unsigned a);
extern unsigned hgFloatScale(unsigned a, int n) __asm__("FUN_00042548");
extern unsigned hgFloatDiv(unsigned a, unsigned b) __asm__("FUN_00042598");
extern unsigned hgFloatSqrt(unsigned a) __asm__("FUN_00042738");
unsigned hgAcos(unsigned x) __asm__("FUN_00042bbc");

unsigned hgAcos(unsigned x)
{
    unsigned lo = 0x33a22168;
    int ax = x & 0x7fffffff;
    unsigned z, p, q, s, r, hi, t;

    if (ax >= 0x3f800000)
        return (int)x < 0 ? 0x40490fda : 0;
    if (ax <= 0x23000000)
        return 0x3fc90fda;
    if (ax < 0x3f000000) {
        z = hgFloatSquare(x);
    } else if ((int)x < 0) {
        z = hgFloatAdd(0x3f800000, x);
        z = hgFloatScale(z, -1);
    } else {
        z = hgFloatAdd(0x3f800000, x ^ 0x80000000);
        z = hgFloatScale(z, -1);
    }
    p = hgFloatMulAdd(z, 0x3811ef08, 0x3a4f7f04);
    p = hgFloatMulAdd(z, p, 0xbd241146);
    p = hgFloatMulAdd(z, p, 0x3e4e0aa8);
    p = hgFloatMulAdd(z, p, 0xbea6b090);
    p = hgFloatMulAdd(z, p, 0x3e2aaaab);
    p = hgFloatMul(z, p);
    q = hgFloatMulAdd(z, 0x3d9dc62e, 0xbf303361);
    q = hgFloatMulAdd(z, q, 0x4001572d);
    q = hgFloatMulAdd(z, q, 0xc019d139);
    q = hgFloatMulAdd(z, q, 0x3f800000);
    r = hgFloatDiv(p, q);
    if (ax < 0x3f000000) {
        return hgFloatAdd(0x3fc90fda,
            hgFloatAdd(x, hgFloatAdd(lo, hgFloatMul(x, r) ^ 0x80000000) ^ 0x80000000) ^ 0x80000000);
    }
    s = hgFloatSqrt(z);
    if ((int)x < 0) {
        return hgFloatAdd(0x40490fda, hgFloatScale(hgFloatAdd(s, hgFloatMulAdd(r, s, lo ^ 0x80000000)), 1) ^ 0x80000000);
    }
    hi = s & 0xfffff000;
    p = hgFloatAdd(z, hgFloatSquare(hi) ^ 0x80000000);
    t = hgFloatDiv(p, hgFloatAdd(s, hi));
    t = hgFloatMulAdd(r, s, t);
    t = hgFloatAdd(hi, t);
    return hgFloatScale(t, 1);
}
