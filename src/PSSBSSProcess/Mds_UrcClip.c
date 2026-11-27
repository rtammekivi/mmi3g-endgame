/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MdsClir {
    int id;
    unsigned int mode;
};

struct Mds {
    unsigned int flags;
    struct GPhoneSrv *srv;
    char pad8[0x1b4 - 0x8];
    unsigned char features[0x77c - 0x1b4];
    char clcc[0x7c8 - 0x77c];
    char clip[4];
};

int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
void FUN_081a2578(void *c, char **p, int *status, int (*conv)(), void **clip, struct MdsClir **clir, int b) __asm__("FUN_081a2578");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int FUN_08046e9c() __asm__("FUN_08046e9c");

void Mds_UrcClip(struct Mds *h, char **line, int *status) __asm__("FUN_0817afc8");

void Mds_UrcClip(struct Mds *h, char **line, int *status)
{
    void *clip = 0;
    struct MdsClir *clir = 0;
    unsigned int v;

    if (GPhoneFlags_TestBit(h->features, 25) != 0)
        FUN_081a2578(h->clip, line, status, FUN_08046bc4, &clip, &clir, 0);
    else if (GPhoneFlags_TestBit(h->features, 26) != 0)
        FUN_081a2578(h->clip, line, status, 0, &clip, &clir, 0);
    else
        FUN_081a2578(h->clip, line, status, FUN_08046e9c, &clip, &clir, 0);
    if (clip != 0) {
        FUN_081a240c(h->clcc);
    } else if (clir != 0) {
        if (clir->mode > 2) {
            *status = 2;
        } else {
            v = clir->mode;
            GPhoneSrv_SendData(h->srv, 4, &v, 0);
        }
        h->flags &= ~4;
    } else {
        *status = 2;
    }
}
