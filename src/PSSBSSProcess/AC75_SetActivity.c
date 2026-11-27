/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x270 - 0x1c];
    unsigned int activity;
    char pad274[0xcc0 - 0x274];
    char timer[4];
};

int GPhoneSrv_SetActivity(struct GPhoneSrv *s, unsigned int activity) __asm__("FUN_0815caa8");
void FUN_08167388(void *t) __asm__("FUN_08167388");

void AC75_SetActivity(struct AC75 *d, int a, int b, unsigned int activity) __asm__("FUN_0816843c");

void AC75_SetActivity(struct AC75 *d, int a, int b, unsigned int activity)
{
    switch (activity) {
    case 0:
        d->activity = activity;
        GPhoneSrv_SetActivity(d->srv, 0);
        break;
    case 1:
        d->activity = activity;
        GPhoneSrv_SetActivity(d->srv, 1);
        break;
    default:
        d->activity = 2;
        GPhoneSrv_SetActivity(d->srv, 2);
        break;
    }
    FUN_08167388(d->timer);
}
