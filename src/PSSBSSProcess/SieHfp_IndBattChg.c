/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetParam15(struct GPhoneSrv *s, int v) __asm__("FUN_0815b014");

void SieHfp_IndBattChg(struct SieHfp *h, unsigned int n, int a, int v) __asm__("FUN_08188328");

void SieHfp_IndBattChg(struct SieHfp *h, unsigned int n, int a, int v)
{
    GPhoneSrv_SetParam15(h->srv, v);
}
