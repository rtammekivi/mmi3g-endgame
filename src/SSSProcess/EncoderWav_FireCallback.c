/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct EncoderWav_FireCallbackData {
    char pad0[12];
    void (*fn)(void *, int);
    void *arg;
};

int EncoderWav_FireCallback(struct EncoderWav_FireCallbackData *d, int *v) __asm__("FUN_080a0044");

int EncoderWav_FireCallback(struct EncoderWav_FireCallbackData *d, int *v)
{
    int r = 0;
    int x = 0;

    if (d == 0 || d->fn == 0)
        r = 1;
    else {
        if (v != 0) {
            x = *v;
            *v = 0;
        }
        d->fn(d->arg, x);
    }
    return r;
}
