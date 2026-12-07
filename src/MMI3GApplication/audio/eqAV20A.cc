/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
int callee090757e8(const char *a, const char *b) __asm__("FUN_0806d7e8");
int eq090757e8(const char *a, const char *b) __asm__("FUN_090757e8");

int eq090757e8(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    if (r)
        r = callee090757e8(a + 8, b + 8);
    if (r)
        r = *(const int *)(a + 12) == *(const int *)(b + 12);
    if (r)
        r = *(const int *)(a + 16) == *(const int *)(b + 16);
    return r;
}

int callee090759d4(const char *a, const char *b) __asm__("FUN_0806d7e8");
int eq090759d4(const char *a, const char *b) __asm__("FUN_090759d4");

int eq090759d4(const char *a, const char *b)
{
    int r = 0;
    if (a == b)
        r = 1;
    else if (*(const int *)(a + 0) == *(const int *)(b + 0) && callee090759d4(a + 4, b + 4) && callee090759d4(a + 8, b + 8) &&
             *(const int *)(a + 12) == *(const int *)(b + 12) && *(const int *)(a + 16) == *(const int *)(b + 16) &&
             (*(const int *)(a + 20) & 0xffffff) == (*(const int *)(b + 20) & 0xffffff))
        r = 1;
    return r;
}

int callee09077638(const char *a, const char *b) __asm__("FUN_0806d7e8");
int eq09077638(const char *a, const char *b) __asm__("FUN_09077638");

int eq09077638(const char *a, const char *b)
{
    int r = 0;
    if (*(const long long *)(a + 0) == *(const long long *)(b + 0) && *(const long long *)(a + 8) == *(const long long *)(b + 8) &&
        *(const int *)(a + 16) == *(const int *)(b + 16) && callee09077638(a + 20, b + 20) && callee09077638(a + 24, b + 24) &&
        *(const int *)(a + 28) == *(const int *)(b + 28))
        r = 1;
    return r;
}

int callee09078180(const char *a, const char *b) __asm__("FUN_0806d7e8");
int eq09078180(const char *a, const char *b) __asm__("FUN_09078180");

int eq09078180(const char *a, const char *b)
{
    int r = 0;
    if (*(const int *)(a + 0) == *(const int *)(b + 0) && *(const int *)(a + 4) == *(const int *)(b + 4) &&
        *(const int *)(a + 8) == *(const int *)(b + 8) && callee09078180(a + 12, b + 12) &&
        *(const int *)(a + 16) == *(const int *)(b + 16))
        r = 1;
    return r;
}

int callee0907b114(const char *a, const char *b) __asm__("FUN_0806d7e8");
int callee0907b114b(const char *a, const char *b) __asm__("FUN_0907b03a");
int eq0907b114(const char *a, const char *b) __asm__("FUN_0907b114");

int eq0907b114(const char *a, const char *b)
{
    if (*(const int *)(a + 0) == *(const int *)(b + 0) && *(const int *)(a + 4) == *(const int *)(b + 4) &&
        callee0907b114(a + 8, b + 8) && *(const int *)(a + 16) == *(const int *)(b + 16) &&
        *(const int *)(a + 20) == *(const int *)(b + 20) && callee0907b114b(a + 24, b + 24) &&
        (*(const int *)(a + 32) & 0xffffff) == (*(const int *)(b + 32) & 0xffffff) && callee0907b114(a + 12, b + 12))
        return 1;
    return 0;
}

int callee0907d0d8(const char *a, const char *b) __asm__("FUN_0806d7e8");
int callee0907d0d8b(const char *a, const char *b) __asm__("FUN_0907cf00");
int eq0907d0d8(const char *a, const char *b) __asm__("FUN_0907d0d8");

int eq0907d0d8(const char *a, const char *b)
{
    if (*(const int *)(a + 0) == *(const int *)(b + 0) && *(const int *)(a + 4) == *(const int *)(b + 4) &&
        callee0907d0d8(a + 8, b + 8) && callee0907d0d8b(a + 12, b + 12) && callee0907d0d8b(a + 20, b + 20))
        return 1;
    return 0;
}

static inline int eqc(const char *x, const char *y) { signed char p = *x; signed char q = *y; return q == p; }
int callee0907b970(const char *a, const char *b) __asm__("FUN_0806d7e8");
int eq0907b970(const char *a, const char *b) __asm__("FUN_0907b970");

int eq0907b970(const char *a, const char *b)
{
    int r = 0;
    if (a == b)
        r = 1;
    else if (eqc(a + 0, b + 0) && *(const int *)(a + 4) == *(const int *)(b + 4) &&
             *(const int *)(a + 8) == *(const int *)(b + 8) && callee0907b970(a + 12, b + 12) &&
             callee0907b970(a + 16, b + 16) && eqc(a + 20, b + 20) &&
             *(const int *)(a + 24) == *(const int *)(b + 24) && *(const int *)(a + 28) == *(const int *)(b + 28))
        r = 1;
    return r;
}
