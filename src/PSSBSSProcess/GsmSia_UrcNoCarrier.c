/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GsmSia {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x248 - 0x14];
    char job[0x250 - 0x248];
    char *cmd;
    char pad254[0x52c - 0x254];
    char ind[4];
};

extern char s_ata[] __asm__("s_08357684");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void GsmSia_UrcOk(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817f608");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void GsmSia_UrcNoCarrier(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817fa68");

void GsmSia_UrcNoCarrier(struct GsmSia *h, char **line, int *status)
{
    if (GPhoneJob_GetState(h->job) == 3 && (h->code == 10 || StarRec_PAL_strcmp(h->cmd, s_ata) == 0))
        GsmSia_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 2);
    FUN_081a240c(h->ind);
}
