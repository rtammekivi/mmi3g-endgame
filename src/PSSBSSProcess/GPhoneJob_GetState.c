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

int GPhoneJob_GetState(struct GPhoneJob *j) __asm__("FUN_081673f6");

int GPhoneJob_GetState(struct GPhoneJob *j)
{
    int ret = -1;

    if (j != 0)
        ret = j->state;
    return ret;
}
