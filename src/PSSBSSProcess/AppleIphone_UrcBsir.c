/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char features[4];
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SetParam6(struct GPhoneSrv *s, int on) __asm__("FUN_0815ae14");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");

void AppleIphone_UrcBsir(struct AppleIphone *d, char **p, int *status) __asm__("FUN_0819d534");

void AppleIphone_UrcBsir(struct AppleIphone *d, char **p, int *status)
{
    unsigned int v;

    GPhoneParse_UInt(p, status, &v, 0);
    if (*status == 1) {
        GPhoneSrv_SetParam6(d->srv, v != 0);
        GPhoneFlags_SetBit(d->features, 3, v != 0);
    }
}
