/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10Clcc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x24c - 0x14];
    char job[0x254 - 0x24c];
    char *cmd;
    char pad258[0x588 - 0x258];
    char ring[4];
};

extern char s_ata[] __asm__("s_083596fc");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void Hfp10Clcc_UrcOk(struct Hfp10Clcc *h, char **line, int *status) __asm__("FUN_08198854");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Hfp10Clcc_UrcNoCarrier(struct Hfp10Clcc *h, char **line, int *status) __asm__("FUN_08198be8");

void Hfp10Clcc_UrcNoCarrier(struct Hfp10Clcc *h, char **line, int *status)
{
    if (GPhoneJob_GetState(h->job) == 3 && (h->code == 10 || StarRec_PAL_strcmp(h->cmd, s_ata) == 0))
        Hfp10Clcc_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 2);
    FUN_081a240c(h->ring);
}
