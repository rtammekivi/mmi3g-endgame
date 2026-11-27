/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x14 - 0x8];
    int type;
    char pad18[0x3d8 - 0x18];
    char job3[0x3e0 - 0x3d8];
    char *cmd;
    char pad3e4[0x77c - 0x3e4];
    char ind[4];
};

extern char s_ata[] __asm__("s_083571e8");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void Mds_UrcOk(struct Mds *h, char **line, int *status) __asm__("FUN_0817b900");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Mds_UrcNoCarrier(struct Mds *h, char **line, int *status) __asm__("FUN_0817c238");

void Mds_UrcNoCarrier(struct Mds *h, char **line, int *status)
{
    if (GPhoneJob_GetState(h->job3) == 3 && (h->type == 10 || StarRec_PAL_strcmp(h->cmd, s_ata) == 0))
        Mds_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 2);
    FUN_081a240c(h->ind);
}
