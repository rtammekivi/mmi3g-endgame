/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int type;
    char pad14[0x11c - 0x14];
    unsigned char flags[4];
    char pad120[0x2d0 - 0x120];
    char job3[0x2d8 - 0x2d0];
    char *cmd;
    char pad2dc[0x3d8 - 0x2dc];
    unsigned int line;
    char pad3dc[0x5c4 - 0x3dc];
    char ring[4];
};

extern char s_ata[] __asm__("s_0835824c");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void SieHfp_UrcOk(struct SieHfp *d, char **line, int *status) __asm__("FUN_0818a2f8");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void SieHfp_UrcNoCarrier(struct SieHfp *d, char **line, int *status) __asm__("FUN_0818a6cc");

void SieHfp_UrcNoCarrier(struct SieHfp *d, char **line, int *status)
{
    if (GPhoneJob_GetState(d->job3) == 3 && (d->type == 10 || StarRec_PAL_strcmp(d->cmd, s_ata) == 0))
        SieHfp_UrcOk(d, line, status);
    GPhoneSrv_SelectLine(d->srv, 2);
    FUN_081a240c(d->ring);
    if (GPhoneFlags_TestBit(d->flags, 19) == 0)
        GPhoneSrv_SetLineState(d->srv, d->line, 0);
}
