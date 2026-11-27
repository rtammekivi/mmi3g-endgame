/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GsmSia {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x408 - 0x94];
    char ind[0x850 - 0x408];
    char cops[0x944 - 0x850];
    char creg[4];
};

int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");
void FUN_081a2c94(void *p) __asm__("FUN_081a2c94");

void GsmSia_IndService(struct GsmSia *h, unsigned int n, int a, int v) __asm__("FUN_0817d4b8");

void GsmSia_IndService(struct GsmSia *h, unsigned int n, int a, int v)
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
