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

int GPhoneTask_Remove(void *l, struct GPhoneJob *id, unsigned int delay) __asm__("FUN_08163518");

int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay)
{
    int ret = 0;
    int r;

    r = GPhoneTask_Remove(j->list, j, delay);
    if (r != 0)
        ret = r;
    else {
        j->state = ret;
        if (j->cb != 0)
            j->cb(j->ctx, result);
    }
    return ret;
}
