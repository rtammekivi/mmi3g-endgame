/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");

void AC75_UrcSmso(struct AC75 *d) __asm__("FUN_0816dcb4");

void AC75_UrcSmso(struct AC75 *d)
{
    GPhoneSrv_SetSimState(d->srv, 2);
}
