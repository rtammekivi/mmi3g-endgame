/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneJob {
    int f0;
    int f4;
    char *cmd;
};

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1b8 - 0x8];
    unsigned char flags[0x39c - 0x1b8];
    struct GPhoneJob job;
    char pad3a8[0x684 - 0x3a8];
    int line;
    char pad688[0x864 - 0x688];
    char clcc[4];
};

extern char s_ata[] __asm__("s_0835a1d8");

int GPhoneSrv_SelectLine(struct GPhoneSrv *s, int line) __asm__("FUN_0815bae8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_081a240c");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void Ecall_UrcError(struct Ecall *h, char **line, int *status) __asm__("FUN_081a096c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void Ecall_UrcNoCarrier(struct Ecall *h, char **line, int *status) __asm__("FUN_081a0bc8");

void Ecall_UrcNoCarrier(struct Ecall *h, char **line, int *status)
{
    GPhoneSrv_SelectLine(h->srv, 2);
    GPhoneInd_AtStart(h->clcc);
    if (GPhoneJob_GetState(&h->job) == 3 && StarRec_PAL_strcmp(h->job.cmd, s_ata) == 0)
        Ecall_UrcError(h, line, status);
    if (GPhoneFlags_TestBit(h->flags, 19) == 0)
        GPhoneSrv_SetLineState(h->srv, h->line, 0);
}
