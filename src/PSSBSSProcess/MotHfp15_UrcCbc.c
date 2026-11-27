/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct HfpCbc {
    int valid;
    int bcs;
    int pad;
    int bcl;
};

struct MotHfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x3a0 - 0x8];
    char cbc[4];
};

int FUN_081a698c(void *c, char **line, int *status, struct HfpCbc *cbc) __asm__("FUN_081a698c");
int GPhoneSrv_SetParam15(struct GPhoneSrv *s, int v) __asm__("FUN_0815b014");

void MotHfp15_UrcCbc(struct MotHfp15 *h, char **line, int *status) __asm__("FUN_0819483c");

void MotHfp15_UrcCbc(struct MotHfp15 *h, char **line, int *status)
{
    struct HfpCbc cbc;

    if (FUN_081a698c(h->cbc, line, status, &cbc) == 0) {
        if (cbc.valid != 0)
            GPhoneSrv_SetParam15(h->srv, cbc.bcl);
    } else {
        *status = 2;
    }
}
