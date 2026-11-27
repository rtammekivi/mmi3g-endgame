/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetParam15(struct GPhoneSrv *s, int v) __asm__("FUN_0815b014");

void MotV3Hfp_IndBattChg(struct MotV3Hfp *h, unsigned int n, int a, int v) __asm__("FUN_0818e2e0");

void MotV3Hfp_IndBattChg(struct MotV3Hfp *h, unsigned int n, int a, int v)
{
    GPhoneSrv_SetParam15(h->srv, v);
}
