/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls -fno-defer-pop */
struct GPhoneJob {
    void *list;
    int state;
    int id;
    unsigned int arg;
    unsigned int timeout;
    void (*cb)(void *ctx, int result);
    void *ctx;
};

int GPhoneTask_Restart(void *l, struct GPhoneJob *id) __asm__("FUN_081635b0");

int GPhoneJob_Restart(struct GPhoneJob *j) __asm__("FUN_081673c4");

int GPhoneJob_Restart(struct GPhoneJob *j)
{
    return GPhoneTask_Restart(j->list, j);
}
