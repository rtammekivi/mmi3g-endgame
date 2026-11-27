/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x270 - 0x1c];
    unsigned int activity;
};

int GPhoneSrv_SetActivity(struct GPhoneSrv *s, unsigned int activity) __asm__("FUN_0815caa8");

void AC75_SyncActivity(struct AC75 *d) __asm__("FUN_08168ad4");

void AC75_SyncActivity(struct AC75 *d)
{
    GPhoneSrv_SetActivity(d->srv, d->activity);
}
