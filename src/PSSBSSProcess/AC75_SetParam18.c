/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetParam18(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae58");

void AC75_SetParam18(struct AC75 *d, int a, int b, int v) __asm__("FUN_08168494");

void AC75_SetParam18(struct AC75 *d, int a, int b, int v)
{
    switch (v) {
    case 0:
        GPhoneSrv_SetParam18(d->srv, 1);
        break;
    case 1:
        GPhoneSrv_SetParam18(d->srv, 2);
        break;
    default:
        GPhoneSrv_SetParam18(d->srv, 0);
        break;
    }
}
