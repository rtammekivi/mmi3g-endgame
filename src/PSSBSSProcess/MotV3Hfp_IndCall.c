/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void MotV3Hfp_IndCall(struct MotV3Hfp *h, unsigned int n, int a, int v) __asm__("FUN_0818e038");

void MotV3Hfp_IndCall(struct MotV3Hfp *h, unsigned int n, int a, int v)
{
    if (v == 0) {
        GPhoneSrv_SetLineState(h->srv, 1, 0);
        GPhoneSrv_SetLineState(h->srv, 2, 0);
    } else {
        GPhoneSrv_SetLineState(h->srv, 1, 5);
    }
}
