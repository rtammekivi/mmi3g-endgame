/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x9c - 0x8];
    unsigned char features[4];
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SetParam6(struct GPhoneSrv *s, int on) __asm__("FUN_0815ae14");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");

void Hfp10_UrcBsir(struct Hfp10 *h, char **p, int *status) __asm__("FUN_08172474");

void Hfp10_UrcBsir(struct Hfp10 *h, char **p, int *status)
{
    int v;

    GPhoneParse_UInt(p, status, &v, 0);
    if (*status == 1) {
        GPhoneSrv_SetParam6(h->srv, v != 0);
        GPhoneFlags_SetBit(h->features, 3, v != 0);
    }
}
