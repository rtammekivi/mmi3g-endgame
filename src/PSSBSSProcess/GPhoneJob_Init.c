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

int GPhoneJob_Init(struct GPhoneJob *j, void *list) __asm__("FUN_081672c0");

int GPhoneJob_Init(struct GPhoneJob *j, void *list)
{
    j->list = list;
    return 0;
}
