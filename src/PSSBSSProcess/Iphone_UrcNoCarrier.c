/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneJobSlot {
    int f0;
    int f4;
    char *cmd;
};

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x248 - 0x14];
    struct GPhoneJobSlot job;
    char pad25c[0x3d4 - 0x254];
    char ind[4];
};

extern char s_ata[] __asm__("s_08359a70");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void Iphone_UrcOk(struct Iphone *h, char **line, int *status) __asm__("FUN_0819b4cc");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void Iphone_UrcNoCarrier(struct Iphone *h, char **line, int *status) __asm__("FUN_0819b688");

void Iphone_UrcNoCarrier(struct Iphone *h, char **line, int *status)
{
    if (GPhoneJob_GetState(&h->job) == 3 && (h->code == 10 || StarRec_PAL_strcmp(h->job.cmd, s_ata) == 0))
        Iphone_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 2);
    GPhoneInd_AtStart(h->ind);
}
