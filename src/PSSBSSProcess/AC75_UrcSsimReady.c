/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
};

int GPhoneSrv_GetSignal(struct GPhoneSrv *d) __asm__("FUN_0815b3de");
void AC75_StartPostInit(struct AC75 *d) __asm__("FUN_0816828c");

void AC75_UrcSsimReady(struct AC75 *d) __asm__("FUN_0816ded4");

void AC75_UrcSsimReady(struct AC75 *d)
{
    if (GPhoneSrv_GetSignal(d->srv) != 3)
        AC75_StartPostInit(d);
}
