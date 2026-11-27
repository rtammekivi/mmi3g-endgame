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

int GPhoneTask_Add(void *l, struct GPhoneJob *id, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

int GPhoneJob_Start(struct GPhoneJob *j, int id, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(void *ctx, int result), void *ctx) __asm__("FUN_081672e4");

int GPhoneJob_Start(struct GPhoneJob *j, int id, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(void *ctx, int result), void *ctx)
{
    j->cb = cb;
    j->id = id;
    j->arg = arg;
    j->timeout = timeout;
    j->ctx = ctx;
    return GPhoneTask_Add(j->list, j, arg, delay, timeout);
}
