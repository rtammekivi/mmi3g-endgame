/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct N6310 {
    void *phone;
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void N6310_IndCall(struct N6310 *h, unsigned int n, int a, int v) __asm__("FUN_08176554");

void N6310_IndCall(struct N6310 *h, unsigned int n, int a, int v)
{
    if (v <= 0) {
        GPhoneSrv_SetLineState(h->srv, 1, 0);
        GPhoneSrv_SetLineState(h->srv, 2, 0);
    } else {
        GPhoneSrv_SetLineState(h->srv, 1, 5);
    }
}
