/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    unsigned int f0 : 3;
    unsigned int pendingReq : 1;
    unsigned int : 28;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    char pad1c[0x1b80 - 0x1c];
    int f1b80;
};

int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");
void AC75_ReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168b74");

int AC75_RegDone(struct AC75 *d, int status) __asm__("FUN_08169060");

int AC75_RegDone(struct AC75 *d, int status)
{
    if (status == 0 && d->f1b80 == 4)
        GPhoneSrv_SetRegState(d->srv, 6);
    else
        GPhoneSrv_SetRegState(d->srv, 0);
    if (d->pendingReq) {
        AC75_ReqDone(d, 0);
        d->pendingReq = 0;
    }
    return 0;
}
