/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x9c - 0x8];
    unsigned char flags[0x368 - 0x9c];
    char f368[4];
};

int FUN_081a68e4(void *r) __asm__("FUN_081a68e4");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetParam15(struct GPhoneSrv *s, int v) __asm__("FUN_0815b014");

void Hfp10_IndBattChg(struct Hfp10 *h, unsigned int n, int a, int v) __asm__("FUN_081718f8");

void Hfp10_IndBattChg(struct Hfp10 *h, unsigned int n, int a, int v)
{
    FUN_081a68e4(h->f368);
    if (GPhoneFlags_TestBit(h->flags, 10) == 0)
        GPhoneSrv_SetParam15(h->srv, v);
}
