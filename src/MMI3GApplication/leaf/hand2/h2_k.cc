/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
struct S { int count; };
unsigned *FUN_092744b8(S *, int);
int FUN_092747ac(void *, int, unsigned *, int *);
unsigned *FUN_092afe6c(S *, int);
int FUN_092b004c(void *, int, unsigned *, int *);
unsigned *FUN_092d4cb8(S *, int);
int FUN_092d546c(void *, int, unsigned *, int *);
unsigned *FUN_092d4cec(S *, int);
int FUN_092d56ac(void *, int, unsigned *, int *);
unsigned *FUN_092d4d54(S *, int);
int FUN_092d575c(void *, int, unsigned *, int *);
unsigned *FUN_092d4d88(S *, int);
int FUN_092d5980(void *, int, unsigned *, int *);
unsigned *FUN_09308258(S *, int);
int FUN_0930a0e8(void *, int, unsigned *, int *);
unsigned *FUN_0930868c(S *, int);
int FUN_0930b648(void *, int, unsigned *, int *);
unsigned *FUN_0934baa4(S *, int);
int FUN_0934d0ec(void *, int, unsigned *, int *);
unsigned *FUN_0934c330(S *, int);
int FUN_0934d214(void *, int, unsigned *, int *);
unsigned *FUN_0934b404(S *, int);
int FUN_0934d2c4(void *, int, unsigned *, int *);
unsigned *FUN_09364824(S *, int);
int FUN_09364c74(void *, int, unsigned *, int *);
unsigned *FUN_093c38fc(S *, int);
int FUN_093c4144(void *, int, unsigned *, int *);
int FUN_09274cb8(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092744b8(s, 0);
    int idx = FUN_092747ac(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_092744b8(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_092b072c(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092afe6c(s, 0);
    int idx = FUN_092b004c(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_092afe6c(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_092d54b8(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092d4cb8(s, 0);
    int idx = FUN_092d546c(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_092d4cb8(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_092d56f8(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092d4cec(s, 0);
    int idx = FUN_092d56ac(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_092d4cec(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_092d57a8(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092d4d54(s, 0);
    int idx = FUN_092d575c(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_092d4d54(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_092d59cc(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_092d4d88(s, 0);
    int idx = FUN_092d5980(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_092d4d88(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_0930a134(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_09308258(s, 0);
    int idx = FUN_0930a0e8(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_09308258(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_0930ba84(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_0930868c(s, 0);
    int idx = FUN_0930b648(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_0930868c(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_0934d138(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_0934baa4(s, 0);
    int idx = FUN_0934d0ec(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_0934baa4(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_0934d260(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_0934c330(s, 0);
    int idx = FUN_0934d214(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_0934c330(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_0934d310(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_0934b404(s, 0);
    int idx = FUN_0934d2c4(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_0934b404(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_093665a8(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_09364824(s, 0);
    int idx = FUN_09364c74(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_09364824(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

int FUN_093c4398(S *s, unsigned *k)
{
    int n = s->count;
    void *base = 0;
    int slot;
    if (n > 0)
        base = FUN_093c38fc(s, 0);
    int idx = FUN_093c4144(base, n, k, &slot);
    if (idx >= s->count)
        goto none;
    {
        unsigned e = *FUN_093c38fc(s, idx);
        if (e > *k)
            goto none;
        if (*k > e)
            goto none;
    }
    goto done;
none:
    idx = -1;
done:
    return idx;
}

}
