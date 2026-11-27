/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: clock_gettime=0x08044fac */
struct timespec {
    unsigned tv_sec;
    long tv_nsec;
};

struct mm_clock {
    int pad[4];
    long long *start;
};

int clock_gettime(int id, struct timespec *ts);

int clock_reset(struct mm_clock *c) __asm__("FUN_08087ca0");
int clock_nop2(void *c) __asm__("FUN_08087ce0");
long long clock_from_us(long long v, unsigned unit) __asm__("FUN_08087d00");
int clock_to_us(long long v, unsigned unit, long long *out) __asm__("FUN_08087f00");
int clock_set(struct mm_clock *c, unsigned unit, long long v) __asm__("FUN_08088120");
long long clock_time(struct mm_clock *c, unsigned unit) __asm__("FUN_08088200");
long long clock_convert(void *c, unsigned from, long long v, unsigned to) __asm__("FUN_080882c0");

int clock_reset(struct mm_clock *c)
{
    struct timespec ts = { 0, 0 };
    int r;

    r = clock_gettime(2, &ts);
    if (r != -1) {
        *c->start = ts.tv_sec;
        r = 0;
    }
    return r;
}

int clock_nop2(void *c)
{
    return 0;
}

long long clock_from_us(long long v, unsigned unit)
{
    long long r = 0;

    switch (unit) {
    case 0:
        r = v;
        break;
    case 1:
        r = v / 20000;
        break;
    case 2:
        r = v / 1000000 * 2997003 / 50000;
        break;
    case 3:
        r = v / 125 * 4;
        break;
    case 4:
        r = v / 10000 * 441;
        break;
    case 5:
        r = v / 125 * 6;
        break;
    case 6:
        r = v / 5000 * 441;
        break;
    case 7:
        r = v / 125 * 12;
        break;
    case 8:
        r = v / 2500 * 441;
        break;
    case 9:
        r = v / 125 * 24;
        break;
    }
    return r;
}

int clock_to_us(long long v, unsigned unit, long long *out)
{
    int e = 0;

    switch (unit) {
    case 0:
        *out = v;
        break;
    case 1:
        *out = v * 20000;
        break;
    case 2:
        *out = v * 1000000 / 2997003 * 50000;
        break;
    case 3:
        *out = v * 125 / 4;
        break;
    case 4:
        *out = v * 10000 / 441;
        break;
    case 5:
        *out = v * 125 / 6;
        break;
    case 6:
        *out = v * 5000 / 441;
        break;
    case 7:
        *out = v * 125 / 12;
        break;
    case 8:
        *out = v * 2500 / 441;
        break;
    case 9:
        *out = v * 125 / 24;
        break;
    default:
        e = 0xfc3;
        break;
    }
    return e;
}

int clock_set(struct mm_clock *c, unsigned unit, long long v)
{
    struct timespec ts = { 0, 0 };
    long long now;
    long long d;
    int e;

    e = clock_gettime(2, &ts);
    if (e == -1)
        return e;
    now = (ts.tv_sec - *c->start) * 1000000 + ts.tv_nsec / 1000;
    e = clock_to_us(v, unit, &d);
    if (e == 0) {
        now += d;
        *c->start = now / 1000000;
    }
    return e;
}

long long clock_time(struct mm_clock *c, unsigned unit)
{
    struct timespec ts = { 0, 0 };
    long long now;

    if (clock_gettime(2, &ts) == -1)
        return 0;
    now = (ts.tv_sec - *c->start) * 1000000 + ts.tv_nsec / 1000;
    return clock_from_us(now, unit);
}

long long clock_convert(void *c, unsigned from, long long v, unsigned to)
{
    long long d;

    if (clock_to_us(v, from, &d) == 0)
        return clock_from_us(d, to);
    return 0;
}
