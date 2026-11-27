/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob {
    char pad0[0x8];
    const char *cmd;
};

struct AppleIphone {
    char pad0[0x94];
    unsigned char flags[0x9c - 0x94];
    int f9c;
    char task[0x330 - 0xa0];
    char job2[0x350 - 0x330];
    int retries;
};

extern const char s_08359c08[] __asm__("s_08359c08");

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void AppleIphone_UrcError(struct AppleIphone *d, char **line, int *status) __asm__("FUN_0819e43c");

void AppleIphone_UrcError(struct AppleIphone *d, char **line, int *status)
{
    struct GPhoneJob *cur;
    unsigned int delay = 100;

    d->f9c = 0;
    GPhoneTask_GetCurrent(d->task, &cur);
    if (cur != 0) {
        if (StarRec_PAL_strcmp(cur->cmd, s_08359c08) == 0)
            GPhoneFlags_SetBit(d->flags, 23, 0);
        if (GPhoneJob_GetState(d->job2) == 3)
            delay = 3000;
        GPhoneJob_Finish(cur, 1, delay);
        d->retries = 0;
    } else {
        *status = 2;
    }
}
