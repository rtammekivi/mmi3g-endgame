/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneJobSlot {
    int f0;
    int f4;
    char *cmd;
};

struct N3230 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x244 - 0x14];
    struct GPhoneJobSlot job;
    char pad250[0x4b4 - 0x250];
    char clcc[4];
};

extern char s_ata[] __asm__("s_08356830");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void N3230_UrcOk(struct N3230 *h, char **line, int *status) __asm__("FUN_08175750");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void N3230_UrcNoCarrier(struct N3230 *h, char **line, int *status) __asm__("FUN_08175a24");

void N3230_UrcNoCarrier(struct N3230 *h, char **line, int *status)
{
    if (GPhoneJob_GetState(&h->job) == 3 && (h->code == 10 || StarRec_PAL_strcmp(h->job.cmd, s_ata) == 0))
        N3230_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 2);
    FUN_081a240c(h->clcc);
}
