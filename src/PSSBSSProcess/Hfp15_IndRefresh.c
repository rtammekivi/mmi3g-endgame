/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneReq;

struct Hfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x58c - 0x8];
    char ind[0x6b0 - 0x58c];
    char clcc[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Hfp15_IndRefresh(struct Hfp15 *d, struct GPhoneReq *req) __asm__("FUN_0818c40c");

void Hfp15_IndRefresh(struct Hfp15 *d, struct GPhoneReq *req)
{
    GPhoneInd_AtStart(d->ind);
    FUN_081a240c(d->clcc);
    GPhoneSrv_Complete(d->srv, req, 0);
}
