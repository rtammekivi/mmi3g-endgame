typedef union {
    long long ll;
    struct {
        unsigned lo;
        int hi;
    } s;
} DW;

long long __ashrdi3(long long a, int b)
{
    DW u, r;
    u.ll = a;
    if (b == 0) return a;
    if (b >= 32) {
        r.s.hi = u.s.hi >> 31;
        r.s.lo = (unsigned)(u.s.hi >> (b - 32));
    } else {
        r.s.hi = u.s.hi >> b;
        r.s.lo = (u.s.lo >> b) | ((unsigned)u.s.hi << (32 - b));
    }
    return r.ll;
}

long long __lshrdi3(long long a, int b)
{
    DW u, r;
    u.ll = a;
    if (b == 0) return a;
    if (b >= 32) {
        r.s.hi = 0;
        r.s.lo = (unsigned)u.s.hi >> (b - 32);
    } else {
        r.s.hi = (int)((unsigned)u.s.hi >> b);
        r.s.lo = (u.s.lo >> b) | ((unsigned)u.s.hi << (32 - b));
    }
    return r.ll;
}
