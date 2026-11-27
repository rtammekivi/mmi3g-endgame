/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotHfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char features[4];
};

void GPhoneFlags_ParseBRSF(unsigned char *f, char **p, int *status) __asm__("FUN_08167560");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetParam6(struct GPhoneSrv *s, int on) __asm__("FUN_0815ae14");

void MotHfp15_UrcBrsf(struct MotHfp15 *d, char **p, int *status) __asm__("FUN_08194654");

void MotHfp15_UrcBrsf(struct MotHfp15 *d, char **p, int *status)
{
    GPhoneFlags_ParseBRSF(d->features, p, status);
    if (GPhoneFlags_TestBit(d->features, 3))
        GPhoneSrv_SetParam6(d->srv, 1);
}
