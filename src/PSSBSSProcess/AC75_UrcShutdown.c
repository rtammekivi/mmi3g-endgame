/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");

void AC75_UrcShutdown(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816d968");

void AC75_UrcShutdown(struct AC75 *d, char **line, int *status, int idx)
{
    GPhoneSrv_SetSimState(d->srv, 3);
}
