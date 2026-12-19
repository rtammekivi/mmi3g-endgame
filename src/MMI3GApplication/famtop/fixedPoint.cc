/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __divdi3_i4=0x0804ab70 */
extern const char sf0624[] __asm__("s_099f0624");
extern const int fixedMax __asm__("d_09d83718");
extern const int fixedMin __asm__("d_09d8371c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int mulDiv(int a, int b, int c) __asm__("FUN_09244fbc");
int mulDiv(int a, int b, int c)
{
    if (c != 0) {
        long long q = (long long)a * b / c;
        long long h = q & 0xffffffff80000000LL;
        if (((h != 0) & (h != 0xffffffff80000000LL)) != 0)
            hbAssertFailed(45, sf0624);
        return (int)q;
    }
    hbAssertFailed(36, sf0624);
    return 0x7fffffff;
}

struct Fixed {
    int v;
    Fixed(int x) : v(x) {}
    Fixed(const Fixed &o) : v(o.v) {}
    Fixed operator+(const Fixed &o) const __asm__("FUN_09244f4c");
    Fixed operator/(const Fixed &o) const __asm__("FUN_09245038");
    Fixed operator*(const Fixed &o) const __asm__("FUN_09245064");
    Fixed operator-() const __asm__("FUN_09245090");
    short round() const __asm__("FUN_09245114");
};

Fixed Fixed::operator+(const Fixed &o) const
{
    if (v <= 0 && o.v < fixedMin - v)
        hbAssertFailed(61, sf0624);
    if (v >= 0 && o.v > fixedMax - v)
        hbAssertFailed(62, sf0624);
    return Fixed(o.v + v);
}

Fixed Fixed::operator/(const Fixed &o) const
{
    return Fixed(mulDiv(v, 0x10000, o.v));
}

Fixed Fixed::operator*(const Fixed &o) const
{
    return Fixed(mulDiv(v, o.v, 0x10000));
}

Fixed Fixed::operator-() const
{
    bool ok = v != fixedMin;
    if (!ok)
        hbAssertFailed(115, sf0624);
    return Fixed(-v);
}

short Fixed::round() const
{
    int r = v;
    if (r < 0)
        r += 0x7fff;
    else
        r += 0x8000;
    return r >> 16;
}
