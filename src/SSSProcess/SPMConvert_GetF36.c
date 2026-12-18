/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SPMConvertData {
    char pad0[36];
    int f36;
};

int SPMConvert_GetF36(struct SPMConvertData *d) __asm__("FUN_08077c10");

int SPMConvert_GetF36(struct SPMConvertData *d)
{
    int r = 0;

    if (d != 0)
        r = d->f36;
    return r;
}
