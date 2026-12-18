/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct TtsUtilData {
    int f0;
    char pad4[4];
    int f8;
};

int TtsUtil_GetF0(struct TtsUtilData *d) __asm__("FUN_080cc1a4");

int TtsUtil_GetF0(struct TtsUtilData *d)
{
    return d->f0;
}

int TtsUtil_GetF8(struct TtsUtilData *d) __asm__("FUN_080cc1b4");

int TtsUtil_GetF8(struct TtsUtilData *d)
{
    return d->f8;
}
