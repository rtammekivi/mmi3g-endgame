/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1b4 - 0x8];
    unsigned char flags[0x658 - 0x1b4];
    char ind[0xa80 - 0x658];
    char cops[0xaf8 - 0xa80];
    char creg[4];
};

int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");
void FUN_081a2c94(void *p) __asm__("FUN_081a2c94");

void Mds_IndService(struct Mds *h, unsigned int n, int a, int v) __asm__("FUN_08178908");

void Mds_IndService(struct Mds *h, unsigned int n, int a, int v)
{
    FUN_081a34c0(h->creg);
    if (GPhoneFlags_TestBit(h->flags, 21) == 0) {
        if (v <= 0)
            GPhoneSrv_SetRegState(h->srv, 0);
        else if (GPhoneInd_GetValue(h->ind, 8) <= 0)
            GPhoneSrv_SetRegState(h->srv, 1);
        else
            GPhoneSrv_SetRegState(h->srv, 5);
        FUN_081a2c94(h->cops);
    }
}
