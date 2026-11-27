/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob {
    char pad0[0x8];
    const char *cmd;
};

struct GsmSiaCall {
    int f0;
    int type;
};

struct GsmSia {
    char pad0[0xc];
    struct GsmSiaCall call;
    char pad14[0x94 - 0x14];
    unsigned char flags[0x98 - 0x94];
    int f98;
    char task[0x248 - 0x9c];
    char job3[0x2d8 - 0x248];
    char job2[0x2f8 - 0x2d8];
    int retries;
};

extern const char s_083573ac[] __asm__("s_083573ac");

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void GsmSia_UrcOk(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817f608");

void GsmSia_UrcOk(struct GsmSia *h, char **line, int *status)
{
    struct GsmSiaCall *c = 0;
    struct GPhoneJob *cur;
    unsigned int delay = 100;

    h->f98 = 0;
    GPhoneTask_GetCurrent(h->task, &cur);
    if (cur != 0) {
        if (StarRec_PAL_strcmp(cur->cmd, s_083573ac) == 0)
            GPhoneFlags_SetBit(h->flags, 23, 1);
        if (GPhoneJob_GetState(h->job2) == 3)
            delay = 3000;
        else if (GPhoneJob_GetState(h->job3) == 3)
            c = &h->call;
        if (c != 0) {
            switch (c->type) {
            case 10:
            case 11:
            case 15:
            case 16:
            case 29:
            case 30:
            case 31:
            case 32:
            case 33:
            case 34:
                delay = 250;
                break;
            }
        }
        GPhoneJob_Finish(cur, 0, delay);
        h->retries = 0;
    } else {
        *status = 2;
    }
}
