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

int GPhoneTask_Delay(void *l, struct GPhoneJob *id, unsigned int delay) __asm__("FUN_081638e0");

int GPhoneJob_Delay(struct GPhoneJob *j, unsigned int delay) __asm__("FUN_081673a4");

int GPhoneJob_Delay(struct GPhoneJob *j, unsigned int delay)
{
    return GPhoneTask_Delay(j->list, j, delay);
}
