/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob {
    int f0;
    int f4;
    char *cmd;
};

struct Iphone {
    char pad0[0x9c];
    char task[0x320 - 0x9c];
    char job2[0x340 - 0x320];
    int retries;
};

extern char s_cpbr[] __asm__("s_08359a64");

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void Iphone_UrcError(struct Iphone *h, char **line, int *status) __asm__("FUN_0819b59c");

void Iphone_UrcError(struct Iphone *h, char **line, int *status)
{
    struct GPhoneJob *cur;
    unsigned int delay = 100;
    int res;

    GPhoneTask_GetCurrent(h->task, &cur);
    if (cur != 0) {
        if (GPhoneJob_GetState(h->job2) == 3)
            delay = 3000;
        res = 1;
        if (StarRec_PAL_strncmp(cur->cmd, s_cpbr, 8) == 0)
            res = 0;
        GPhoneJob_Finish(cur, res, delay);
        h->retries = 0;
    } else {
        *status = 2;
    }
}
