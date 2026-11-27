/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x254 - 0x1c];
    unsigned int caps;
    char pad258[0xd98 - 0x258];
    char ind[4];
    char padd9c[0x10a0 - 0xd9c];
    char pin[4];
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_GetSignal(struct GPhoneSrv *d) __asm__("FUN_0815b3de");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");
int FUN_081a3070(void *p) __asm__("FUN_081a3070");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void AC75_UrcSCKS(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816d720");

void AC75_UrcSCKS(struct AC75 *d, char **line, int *status, int idx)
{
    unsigned int v;

    if (GPhoneParse_UInt(line, status, &v, ',') != 0)
        GPhoneParse_UInt(line, status, &v, 0);
    if (*status == 1) {
        switch (v) {
        case 0:
            GPhoneSrv_SetParam17(d->srv, 1);
            GPhoneSrv_SetRegState(d->srv, 0);
            break;
        case 1:
            if (GPhoneSrv_GetSignal(d->srv) != 3)
                GPhoneSrv_SetParam17(d->srv, 2);
            break;
        case 2:
            if ((d->caps & 0xfc00) == 0xa800) {
                GPhoneSrv_SetParam17(d->srv, 1);
                GPhoneSrv_SetRegState(d->srv, 0);
            } else {
                GPhoneSrv_SetParam17(d->srv, 4);
            }
            break;
        }
    }
    FUN_081a3070(d->pin);
    GPhoneInd_AtStart(d->ind);
}
