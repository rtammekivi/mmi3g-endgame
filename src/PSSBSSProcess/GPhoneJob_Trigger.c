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

int GPhoneTask_Trigger(void *l, struct GPhoneJob *id) __asm__("FUN_08163862");

int GPhoneJob_Trigger(struct GPhoneJob *j) __asm__("FUN_08167388");

int GPhoneJob_Trigger(struct GPhoneJob *j)
{
    return GPhoneTask_Trigger(j->list, j);
}
