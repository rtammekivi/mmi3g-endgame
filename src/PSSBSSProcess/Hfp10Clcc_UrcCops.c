/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct Hfp10Clcc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x88c - 0x8];
    char cops[4];
};

int FUN_081a2d48(void *c, char **line, int *status, struct GPhoneSrvOperIn *oper) __asm__("FUN_081a2d48");
int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in) __asm__("FUN_0815c4b4");

void Hfp10Clcc_UrcCops(struct Hfp10Clcc *h, char **line, int *status) __asm__("FUN_08198250");

void Hfp10Clcc_UrcCops(struct Hfp10Clcc *h, char **line, int *status)
{
    struct GPhoneSrvOperIn oper;

    if (FUN_081a2d48(h->cops, line, status, &oper) == 0) {
        if (oper.mode != 0)
            GPhoneSrv_SetOperator(h->srv, &oper);
    } else {
        *status = 2;
    }
}
