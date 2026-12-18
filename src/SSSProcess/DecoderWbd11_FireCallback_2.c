/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct DecoderWbd11_FireCallback_2Data {
    char pad0[8];
    void (*fn)(void *, int);
    void *arg;
};

int DecoderWbd11_FireCallback_2(struct DecoderWbd11_FireCallback_2Data *d, int *v) __asm__("FUN_080a3c4c");

int DecoderWbd11_FireCallback_2(struct DecoderWbd11_FireCallback_2Data *d, int *v)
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
