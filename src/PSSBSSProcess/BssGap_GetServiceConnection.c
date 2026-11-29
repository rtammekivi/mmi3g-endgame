/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapSvcConn {
    int f[5];
};

struct BssGap {
    void *owner;
    char pad04[0x2c - 0x04];
    int svcCount;
    int f30;
    struct BssGapSvcConn *svcList;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_handle[] __asm__("s_083661fc");
extern const char s_list[] __asm__("s_08366238");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

struct BssGapSvcConn *BssGap_GetServiceConnection(int id) __asm__("FUN_081b033c");

struct BssGapSvcConn *BssGap_GetServiceConnection(int id)
{
    struct BssGapSvcConn *c = 0;

    if (id < 1 || bssgap.svcCount < id)
        CDispatcher_SendError2Router(bssgap.owner, s_handle);
    else if (bssgap.svcList == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_list);
    else
        {
        id--;
        c = &bssgap.svcList[id];
    }
    return c;
}
