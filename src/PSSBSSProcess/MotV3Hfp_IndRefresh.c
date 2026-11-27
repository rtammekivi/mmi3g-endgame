/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneReq;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x380 - 0x8];
    char ind[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void MotV3Hfp_IndRefresh(struct MotV3Hfp *d, struct GPhoneReq *req) __asm__("FUN_0818f184");

void MotV3Hfp_IndRefresh(struct MotV3Hfp *d, struct GPhoneReq *req)
{
    GPhoneInd_AtStart(d->ind);
    GPhoneSrv_Complete(d->srv, req, 0);
}
