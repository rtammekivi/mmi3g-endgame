/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct N6310 {
    void *phone;
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetParam15(struct GPhoneSrv *s, int v) __asm__("FUN_0815b014");

void N6310_IndBattChg(struct N6310 *h, unsigned int n, int a, int v) __asm__("FUN_081766c0");

void N6310_IndBattChg(struct N6310 *h, unsigned int n, int a, int v)
{
    GPhoneSrv_SetParam15(h->srv, v);
}
