/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneJob {
    void *list;
    int state;
    char *cmd;
};

struct GsmSia {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[4];
    int err;
    char task[0x2d8 - 0x9c];
    char job2[0x2f8 - 0x2d8];
    int retries;
    char pad2fc[0x8c8 - 0x2fc];
    char reg[4];
};

extern char s_btrh[] __asm__("s_083573ac");

int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a3070(void *r) __asm__("FUN_081a3070");
int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void GsmSia_UrcError(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817f804");

void GsmSia_UrcError(struct GsmSia *h, char **line, int *status)
{
    struct GPhoneJob *cur;
    unsigned int delay = 100;

    if (GPhoneSrv_GetState(h->srv) == 2)
        FUN_081a3070(h->reg);
    h->err = 0;
    GPhoneTask_GetCurrent(h->task, &cur);
    if (cur != 0) {
        if (StarRec_PAL_strcmp(cur->cmd, s_btrh) == 0)
            GPhoneFlags_SetBit(h->flags, 23, 0);
        if (GPhoneJob_GetState(h->job2) == 3)
            delay = 3000;
        GPhoneJob_Finish(cur, 1, delay);
        h->retries = 0;
    } else {
        *status = 2;
    }
}
