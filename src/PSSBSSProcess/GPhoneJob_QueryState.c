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

int GPhoneJob_QueryState(struct GPhoneJob *j, int *state) __asm__("FUN_0816740c");

int GPhoneJob_QueryState(struct GPhoneJob *j, int *state)
{
    int ret = 0;

    if (j != 0) {
        *state = j->state;
        ret = 1;
    }
    return ret;
}
