/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x440 - 0x94];
    char ind[0x888 - 0x440];
    char f88c[0x900 - 0x888];
    char creg[4];
};

int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");
void FUN_081a2c94(void *p) __asm__("FUN_081a2c94");

void AppleIphone_IndService(struct AppleIphone *h, unsigned int n, int a, int v) __asm__("FUN_0819c354");

void AppleIphone_IndService(struct AppleIphone *h, unsigned int n, int a, int v)
{
    FUN_081a34c0(h->creg);
    if (GPhoneFlags_TestBit(h->flags, 21) == 0) {
        if (v <= 0)
            GPhoneSrv_SetRegState(h->srv, 0);
        else if (GPhoneInd_GetValue(h->ind, 8) <= 0)
            GPhoneSrv_SetRegState(h->srv, 1);
        else
            GPhoneSrv_SetRegState(h->srv, 5);
        FUN_081a2c94(h->f88c);
    }
}
