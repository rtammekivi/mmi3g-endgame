/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int type;
    char pad14[0x790 - 0x14];
    char info[4];
};

extern const char s_cdma[] __asm__("s_08358a6c");
extern const char s_gsm[] __asm__("s_08358a6c+8");

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int GPhoneSrv_SetParam27(struct GPhoneSrv *s, int v) __asm__("FUN_0815b0d0");

void MotV3Hfp_UrcInfo(struct MotV3Hfp *d, char **line, int *status) __asm__("FUN_0818fca0");

void MotV3Hfp_UrcInfo(struct MotV3Hfp *d, char **line, int *status)
{
    int mode = 0;

    switch (d->type) {
        case 45:
        case 46:
        case 48:
        case 49:
        case 51:
            FUN_081a5e30(d->info, line, status);
            return;
    }
    if (StarRec_PAL_strstr(*line, s_cdma) != 0)
        mode = 2;
    else if (StarRec_PAL_strstr(*line, s_gsm) != 0)
        mode = 1;
    GPhoneSrv_SetParam27(d->srv, mode);
}
