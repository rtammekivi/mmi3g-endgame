/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob {
    char pad0[0x8];
    const char *cmd;
};

struct MotHfp15Call {
    int f0;
    int type;
};

struct MotHfp15;

typedef void (*MotHfp15Urc)(struct MotHfp15 *h, char **line, int *status);

struct MotHfp15 {
    char pad0[0xc];
    struct MotHfp15Call call;
    char pad14[0x94 - 0x14];
    unsigned char flags[0x9c - 0x94];
    int f9c;
    char task[0x24c - 0xa0];
    char job3[0x33c - 0x24c];
    char job2[0x35c - 0x33c];
    int retries;
    char pad360[0x39c - 0x360];
    MotHfp15Urc urc;
};

extern const char s_08358fe4[] __asm__("s_08358fe4");

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void MotHfp15_UrcOk(struct MotHfp15 *h, char **line, int *status) __asm__("FUN_081954f8");

void MotHfp15_UrcOk(struct MotHfp15 *h, char **line, int *status)
{
    struct MotHfp15Call *c = 0;
    struct GPhoneJob *cur;
    unsigned int delay = 100;

    h->f9c = 0;
    GPhoneTask_GetCurrent(h->task, &cur);
    if (cur != 0) {
        if (StarRec_PAL_strcmp(cur->cmd, s_08358fe4) == 0)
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
    } else if (h->urc != MotHfp15_UrcOk) {
        *status = 2;
    }
}
