/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    unsigned int f0 : 2;
    unsigned int urcPending : 1;
    unsigned int : 29;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    char pad1c[0xebc - 0x1c];
    char slcc[4];
};

struct AC75CallWait {
    int mode;
    int cls;
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");

void AC75_UrcCcwa(struct AC75 *d, char **p, int *status) __asm__("FUN_0816ba08");

void AC75_UrcCcwa(struct AC75 *d, char **p, int *status)
{
    int mode;
    struct AC75CallWait cw;
    void *ptr;

    if (**p == '(') {
        *status = 2;
    } else if (**p == '"') {
        FUN_081a240c(d->slcc);
    } else {
        if (GPhoneParse_UInt(p, status, &mode, ',') != 0) {
            GPhoneParse_UInt(p, status, &cw.cls, 0);
            if ((unsigned int)mode > 1)
                *status = 2;
            if (*status == 1) {
                ptr = &cw;
                cw.mode = mode;
                GPhoneSrv_SendData(d->srv, 3, &ptr, sizeof cw);
            }
        } else {
            *status = 2;
        }
        d->urcPending = 0;
    }
}
