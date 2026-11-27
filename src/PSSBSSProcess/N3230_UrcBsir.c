/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct N3230 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char features[4];
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SetParam6(struct GPhoneSrv *s, int on) __asm__("FUN_0815ae14");
int GPhoneFlags_SetBit(unsigned char *f, int n, int v) __asm__("FUN_081674ac");

void N3230_UrcBsir(struct N3230 *d, char **p, int *status) __asm__("FUN_08175118");

void N3230_UrcBsir(struct N3230 *d, char **p, int *status)
{
    int v;

    GPhoneParse_UInt(p, status, &v, 0);
    if (*status == 1) {
        GPhoneSrv_SetParam6(d->srv, v != 0);
        GPhoneFlags_SetBit(d->features, 3, v != 0);
    }
}
