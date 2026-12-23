unsigned hgFloor(unsigned x)
{
    unsigned r = x;
    register unsigned t __asm__("r1") = x + x;
    register int e __asm__("r3") = t;
    register int s __asm__("r2");
    register int m __asm__("r4");

    e = (unsigned)e >> 24;
    e -= 126;
    s = e;
    if (e > 30)
        s = 31;
    s = -s;
    t = 0xff000000;
    m = t;
    m >>= -s;
    s = ~m & ((int)r >> 31);
    if (e > 0) {
        r += s;
        r &= m;
    } else {
        r = r > 0x80000000 ? 0xbf800000 : r & 0x80000000;
    }
    return r;
}
