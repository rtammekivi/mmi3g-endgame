/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0xd98 - 0x1c];
    char tmrD98[0xebc - 0xd98];
    char slcc[0x1064 - 0xebc];
    char cpas[0x10a0 - 0x1064];
    char t10a0[0x111c - 0x10a0];
    char ring[0x1154 - 0x111c];
    char r1154[0x1b08 - 0x1154];
    char ceer1[0x1b44 - 0x1b08];
    char ceer2[4];
};

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneInd_AtCancel(void *ind) __asm__("FUN_08167880");
int FUN_081a243c(void *t) __asm__("FUN_081a243c");
int GPhoneAtReq_Cancel(void *r) __asm__("FUN_08167d50");
int FUN_081a3088(void *t) __asm__("FUN_081a3088");
int FUN_081a3568(void *t) __asm__("FUN_081a3568");
int FUN_081a3830(void *t) __asm__("FUN_081a3830");
void AC75_ReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168b74");

void AC75_ShutdownDone(struct AC75 *d, unsigned int status) __asm__("FUN_081693c8");

void AC75_ShutdownDone(struct AC75 *d, unsigned int status)
{
    if (status == 0)
        GPhoneSrv_SetSimState(d->srv, 3);
    else
        GPhoneSrv_SetSimState(d->srv, 6);
    GPhoneInd_AtCancel(d->tmrD98);
    FUN_081a243c(d->slcc);
    GPhoneAtReq_Cancel(d->cpas);
    FUN_081a3088(d->t10a0);
    FUN_081a3568(d->ring);
    FUN_081a3830(d->r1154);
    GPhoneAtReq_Cancel(d->ceer1);
    GPhoneAtReq_Cancel(d->ceer2);
    AC75_ReqDone(d, status);
}
