/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GsmSia {
    unsigned int f0;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x358 - 0x94];
    char cbc[4];
};

int FUN_081a68e4(void *r) __asm__("FUN_081a68e4");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetParam15(struct GPhoneSrv *s, int v) __asm__("FUN_0815b014");

void GsmSia_IndBattChg(struct GsmSia *h, unsigned int n, int a, int v) __asm__("FUN_0817d5cc");

void GsmSia_IndBattChg(struct GsmSia *h, unsigned int n, int a, int v)
{
    FUN_081a68e4(h->cbc);
    if (GPhoneFlags_TestBit(h->flags, 10) == 0)
        GPhoneSrv_SetParam15(h->srv, v);
}
