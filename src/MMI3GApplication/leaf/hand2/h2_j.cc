/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
struct SFUN_09274f00 { int count; int pad[4]; int f; };
void *FUN_092744b8(SFUN_09274f00 *, int);
int FUN_092747ac(void *, int, unsigned *, int *);
unsigned *FUN_092744f0(SFUN_09274f00 *, int);
void FUN_09274d98(SFUN_09274f00 *, int, int, unsigned *);
int FUN_09274f00(SFUN_09274f00 *s0, unsigned *k)
{
    register SFUN_09274f00 *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092744b8(s, 0);
    int idx = FUN_092747ac(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_092744f0(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_09274d98(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_092b1f40 { int count; int pad[9]; int f; };
void *FUN_092afe6c(SFUN_092b1f40 *, int);
int FUN_092b004c(void *, int, unsigned *, int *);
unsigned *FUN_092afedc(SFUN_092b1f40 *, int);
void FUN_092b1dd4(SFUN_092b1f40 *, int, int, unsigned *);
int FUN_092b1f40(SFUN_092b1f40 *s0, unsigned *k)
{
    register SFUN_092b1f40 *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092afe6c(s, 0);
    int idx = FUN_092b004c(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_092afedc(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_092b1dd4(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_092d5bc8 { int count; int pad[3]; int f; };
void *FUN_092d4d88(SFUN_092d5bc8 *, int);
int FUN_092d5980(void *, int, unsigned *, int *);
unsigned *FUN_092d4900(SFUN_092d5bc8 *, int);
void FUN_092d51e0(SFUN_092d5bc8 *, int, int, unsigned *);
int FUN_092d5bc8(SFUN_092d5bc8 *s0, unsigned *k)
{
    register SFUN_092d5bc8 *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092d4d88(s, 0);
    int idx = FUN_092d5980(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_092d4900(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_092d51e0(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_092d81bc { int count; int pad[3]; int f; };
void *FUN_092d4cb8(SFUN_092d81bc *, int);
int FUN_092d546c(void *, int, unsigned *, int *);
unsigned *FUN_092d4c84(SFUN_092d81bc *, int);
void FUN_092d80bc(SFUN_092d81bc *, int, int, unsigned *);
int FUN_092d81bc(SFUN_092d81bc *s0, unsigned *k)
{
    register SFUN_092d81bc *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092d4cb8(s, 0);
    int idx = FUN_092d546c(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_092d4c84(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_092d80bc(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_092d8410 { int count; int pad[3]; int f; };
void *FUN_092d4d54(SFUN_092d8410 *, int);
int FUN_092d575c(void *, int, unsigned *, int *);
unsigned *FUN_092d4d20(SFUN_092d8410 *, int);
void FUN_092d8310(SFUN_092d8410 *, int, int, unsigned *);
int FUN_092d8410(SFUN_092d8410 *s0, unsigned *k)
{
    register SFUN_092d8410 *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092d4d54(s, 0);
    int idx = FUN_092d575c(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_092d4d20(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_092d8310(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_092d86bc { int count; int pad[3]; int f; };
void *FUN_092d4cec(SFUN_092d86bc *, int);
int FUN_092d56ac(void *, int, unsigned *, int *);
unsigned *FUN_092d53a8(SFUN_092d86bc *, int);
void FUN_092d85bc(SFUN_092d86bc *, int, int, unsigned *);
int FUN_092d86bc(SFUN_092d86bc *s0, unsigned *k)
{
    register SFUN_092d86bc *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092d4cec(s, 0);
    int idx = FUN_092d56ac(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_092d53a8(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_092d85bc(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_0930b7ec { int count; int pad[3]; int f; };
void *FUN_09308258(SFUN_0930b7ec *, int);
int FUN_0930a0e8(void *, int, unsigned *, int *);
unsigned *FUN_09308224(SFUN_0930b7ec *, int);
void FUN_0930b6ec(SFUN_0930b7ec *, int, int, unsigned *);
int FUN_0930b7ec(SFUN_0930b7ec *s0, unsigned *k)
{
    register SFUN_0930b7ec *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_09308258(s, 0);
    int idx = FUN_0930a0e8(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_09308224(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_0930b6ec(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_0930be2c { int count; int pad[7]; int f; };
void *FUN_0930868c(SFUN_0930be2c *, int);
int FUN_0930b648(void *, int, unsigned *, int *);
unsigned *FUN_0930984c(SFUN_0930be2c *, int);
void FUN_0930bcc0(SFUN_0930be2c *, int, int, unsigned *);
int FUN_0930be2c(SFUN_0930be2c *s0, unsigned *k)
{
    register SFUN_0930be2c *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_0930868c(s, 0);
    int idx = FUN_0930b648(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_0930984c(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_0930bcc0(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_0934ea3c { int count; int pad[4]; int f; };
void *FUN_0934baa4(SFUN_0934ea3c *, int);
int FUN_0934d0ec(void *, int, unsigned *, int *);
unsigned *FUN_0934c5c0(SFUN_0934ea3c *, int);
void FUN_0934e8d4(SFUN_0934ea3c *, int, int, unsigned *);
int FUN_0934ea3c(SFUN_0934ea3c *s0, unsigned *k)
{
    register SFUN_0934ea3c *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_0934baa4(s, 0);
    int idx = FUN_0934d0ec(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_0934c5c0(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_0934e8d4(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_0934ef7c { int count; int pad[4]; int f; };
void *FUN_0934b404(SFUN_0934ef7c *, int);
int FUN_0934d2c4(void *, int, unsigned *, int *);
unsigned *FUN_0934c550(SFUN_0934ef7c *, int);
void FUN_0934ee14(SFUN_0934ef7c *, int, int, unsigned *);
int FUN_0934ef7c(SFUN_0934ef7c *s0, unsigned *k)
{
    register SFUN_0934ef7c *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_0934b404(s, 0);
    int idx = FUN_0934d2c4(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_0934c550(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_0934ee14(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_0935072c { int count; int pad[10]; int f; };
void *FUN_0934c330(SFUN_0935072c *, int);
int FUN_0934d214(void *, int, unsigned *, int *);
unsigned *FUN_0934c368(SFUN_0935072c *, int);
void FUN_093505c4(SFUN_0935072c *, int, int, unsigned *);
int FUN_0935072c(SFUN_0935072c *s0, unsigned *k)
{
    register SFUN_0935072c *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_0934c330(s, 0);
    int idx = FUN_0934d214(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_0934c368(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_093505c4(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_0935ce94 { int count; int pad[3]; int f; };
void *FUN_0935cd10(SFUN_0935ce94 *, int);
int FUN_0935ccc4(void *, int, unsigned *, int *);
unsigned *FUN_0935ca90(SFUN_0935ce94 *, int);
void FUN_0935cd94(SFUN_0935ce94 *, int, int, unsigned *);
int FUN_0935ce94(SFUN_0935ce94 *s0, unsigned *k)
{
    register SFUN_0935ce94 *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_0935cd10(s, 0);
    int idx = FUN_0935ccc4(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_0935ca90(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_0935cd94(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_09366a70 { int count; int pad[7]; int f; };
void *FUN_09364824(SFUN_09366a70 *, int);
int FUN_09364c74(void *, int, unsigned *, int *);
unsigned *FUN_09363de8(SFUN_09366a70 *, int);
void FUN_0936643c(SFUN_09366a70 *, int, int, unsigned *);
int FUN_09366a70(SFUN_09366a70 *s0, unsigned *k)
{
    register SFUN_09366a70 *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_09364824(s, 0);
    int idx = FUN_09364c74(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_09363de8(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_0936643c(s, idx, 1, k);
    added = 1;
done:
    return added;
}

struct SFUN_093c48a8 { int count; int pad[4]; int f; };
void *FUN_093c38fc(SFUN_093c48a8 *, int);
int FUN_093c4144(void *, int, unsigned *, int *);
unsigned *FUN_093c38c4(SFUN_093c48a8 *, int);
void FUN_093c4740(SFUN_093c48a8 *, int, int, unsigned *);
int FUN_093c48a8(SFUN_093c48a8 *s0, unsigned *k)
{
    register SFUN_093c48a8 *s __asm__("r9") = s0;
    int added = 0;
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_093c38fc(s, 0);
    int idx = FUN_093c4144(base, n, k, &slot);
    if (s->f != 0)
        goto ins;
    if (idx >= s->count)
        goto ins;
    {
        unsigned e = *FUN_093c38c4(s, idx);
        if (e > *k)
            goto ins;
        if (*k > e)
            goto ins;
    }
    goto done;
ins:
    FUN_093c4740(s, idx, 1, k);
    added = 1;
done:
    return added;
}

}
