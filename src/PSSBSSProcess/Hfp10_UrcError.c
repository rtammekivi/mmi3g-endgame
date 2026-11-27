/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob {
    int f0;
    int f4;
    char *cmd;
};

struct Hfp10 {
    char pad0[0xa4];
    char task[0x328 - 0xa4];
    char job2[0x348 - 0x328];
    int retries;
};

extern char s_cpbr[] __asm__("s_08356480");

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void Hfp10_UrcError(struct Hfp10 *h, char **line, int *status) __asm__("FUN_0817348c");

void Hfp10_UrcError(struct Hfp10 *h, char **line, int *status)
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
