/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SAIPSrcData {
    int f0;
    int f4;
};

int SAIPSrc_SetF0(struct SAIPSrcData *d, int v) __asm__("FUN_0809aa7e");

int SAIPSrc_SetF0(struct SAIPSrcData *d, int v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 4;
    else
        d->f0 = v;
    return r;
}

int SAIPSrc_ReadF0(struct SAIPSrcData *d, int *v) __asm__("FUN_0809aaa2");

int SAIPSrc_ReadF0(struct SAIPSrcData *d, int *v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 4;
    else
        *v = d->f0;
    return r;
}

int SAIPSrc_SetF4(struct SAIPSrcData *d, int v) __asm__("FUN_0809aac8");

int SAIPSrc_SetF4(struct SAIPSrcData *d, int v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 4;
    else
        d->f4 = v;
    return r;
}

int SAIPSrc_ReadF4(struct SAIPSrcData *d, int *v) __asm__("FUN_0809aaec");

int SAIPSrc_ReadF4(struct SAIPSrcData *d, int *v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 4;
    else
        *v = d->f4;
    return r;
}
