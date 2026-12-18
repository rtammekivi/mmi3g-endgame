/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct EncoderWbe11Data {
    char pad0[36];
    int f36;
};

int EncoderWbe11_ReadF36(struct EncoderWbe11Data *d, int *v) __asm__("FUN_080a4b1c");

int EncoderWbe11_ReadF36(struct EncoderWbe11Data *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 1;
    } else {
        *v = d->f36;
        r = 0;
    }
    return r;
}
