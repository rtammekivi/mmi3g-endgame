/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct ExportChannelData {
    char pad0[24];
    int f24;
};

int ExportChannel_ReadF24(struct ExportChannelData *d, int *v) __asm__("FUN_080e3754");

int ExportChannel_ReadF24(struct ExportChannelData *d, int *v)
{
    int r = 0;

    if (d == 0 || v == 0)
        r = 1;
    else
        *v = d->f24;
    return r;
}
