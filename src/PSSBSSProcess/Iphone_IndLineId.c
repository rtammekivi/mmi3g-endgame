/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x3d4 - 0x8];
    char ind[4];
};

int GPhoneSrv_SetLineId(struct GPhoneSrv *d, int id) __asm__("FUN_0815c3e8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void Iphone_IndLineId(void *p, unsigned int n, int a, int v) __asm__("FUN_08199bd8");

void Iphone_IndLineId(void *p, unsigned int n, int a, int v)
{
    struct Iphone *h = p;

    switch (v) {
    case 1:
        GPhoneSrv_SetLineId(h->srv, 1);
        break;
    case 0:
        GPhoneSrv_SetLineId(h->srv, 0);
        break;
    }
    GPhoneInd_AtStart(h->ind);
}
