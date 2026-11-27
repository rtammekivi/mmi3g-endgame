/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MdsCallWait {
    unsigned int mode;
    int cls;
};

struct Mds {
    unsigned int f0 : 2;
    unsigned int urcPending : 1;
    unsigned int : 29;
    char pad4[0x1b4 - 0x4];
    unsigned char flags[0x1c8 - 0x1b4];
    struct MdsCallWait cw[8];
    char pad208[0x77c - 0x208];
    char clcc[0x924 - 0x77c];
    char ccwa[4];
};

int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
void FUN_081a28c0(void *c, char **p, int *status, int (*conv)(), void **ccwa, int a, int b) __asm__("FUN_081a28c0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int FUN_08046e9c() __asm__("FUN_08046e9c");

void Mds_UrcCcwa(struct Mds *h, char **line, int *status) __asm__("FUN_0817a8c4");

void Mds_UrcCcwa(struct Mds *h, char **line, int *status)
{
    void *ccwa = 0;
    unsigned int mode;
    int cls;
    unsigned int i;

    if (**line == '(') {
        *status = 2;
    } else if (**line == '"') {
        if (GPhoneFlags_TestBit(h->flags, 25) != 0)
            FUN_081a28c0(h->ccwa, line, status, FUN_08046bc4, &ccwa, 0, 0);
        else if (GPhoneFlags_TestBit(h->flags, 26) != 0)
            FUN_081a28c0(h->ccwa, line, status, 0, &ccwa, 0, 0);
        else
            FUN_081a28c0(h->ccwa, line, status, FUN_08046e9c, &ccwa, 0, 0);
        FUN_081a240c(h->clcc);
    } else {
        if (GPhoneParse_UInt(line, status, &mode, ',') != 0) {
            GPhoneParse_UInt(line, status, (unsigned int *)&cls, 0);
            if (mode > 1)
                *status = 2;
            if (*status == 1) {
                for (i = 0; i < 8; i++)
                    if (h->cw[i].cls == cls)
                        h->cw[i].mode = mode;
            }
        } else {
            *status = 2;
        }
        h->urcPending = 0;
    }
}
