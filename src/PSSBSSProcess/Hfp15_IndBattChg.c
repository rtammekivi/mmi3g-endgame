/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp15 {
    void *phone;
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetParam15(struct GPhoneSrv *s, int v) __asm__("FUN_0815b014");

void Hfp15_IndBattChg(struct Hfp15 *h, unsigned int n, int a, int v) __asm__("FUN_0818b528");

void Hfp15_IndBattChg(struct Hfp15 *h, unsigned int n, int a, int v)
{
    GPhoneSrv_SetParam15(h->srv, v);
}
