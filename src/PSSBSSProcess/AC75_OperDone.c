/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct AC75 {
    unsigned int f0 : 3;
    unsigned int pendingReq : 1;
    unsigned int : 28;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    char pad1c[0xc8c - 0x1c];
    struct GPhoneSrvOperIn oper;
    char padcc0[0x111c - 0xcc0];
    char ring[4];
};

int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in) __asm__("FUN_0815c4b4");
void AC75_ReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168b74");
int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");

void AC75_OperDone(struct AC75 *d, unsigned int status) __asm__("FUN_081690b8");

void AC75_OperDone(struct AC75 *d, unsigned int status)
{
    if (status != 0) {
        d->oper.mccMnc[0] = 0;
        d->oper.longName[0] = 0;
        d->oper.shortName[0] = 0;
        d->oper.code = 4;
        GPhoneSrv_SetOperator(d->srv, &d->oper);
        AC75_ReqDone(d, status);
    } else {
        d->pendingReq = 1;
        FUN_081a34c0(d->ring);
    }
}
