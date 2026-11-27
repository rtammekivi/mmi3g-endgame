/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x380 - 0x8];
    char ind[0x600 - 0x380];
    char f600[4];
};

int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");
void FUN_081a2c94(void *p) __asm__("FUN_081a2c94");

void Hfp_IndService(struct Hfp *h, unsigned int n, int a, int v) __asm__("FUN_0816f694");

void Hfp_IndService(struct Hfp *h, unsigned int n, int a, int v)
{
    if (v <= 0)
        GPhoneSrv_SetRegState(h->srv, 0);
    else if (GPhoneInd_GetValue(h->ind, 8) <= 0)
        GPhoneSrv_SetRegState(h->srv, 1);
    else
        GPhoneSrv_SetRegState(h->srv, 5);
    FUN_081a2c94(h->f600);
}
