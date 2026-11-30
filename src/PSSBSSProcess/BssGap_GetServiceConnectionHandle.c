/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapSvcConn {
    int f00;
    const char *address;
    const char *service;
    const char *local;
    const char *remote;
};

struct BssGap {
    void *owner;
    char pad04[0x2c - 0x04];
    int maxServiceConnections;
    char pad30[0x34 - 0x30];
    struct BssGapSvcConn *svcConns;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_gh_list[] __asm__("s_083661bc");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int BssGap_GetServiceConnectionHandle(const char *address, const char *service, const char *local, const char *remote) __asm__("FUN_081b0270");

int BssGap_GetServiceConnectionHandle(const char *address, const char *service, const char *local, const char *remote)
{
    int handle = -1;
    int i;

    if (bssgap.svcConns == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_gh_list);
    else for (i = 0; i < bssgap.maxServiceConnections; i++) {
        if (bssgap.svcConns[i].address != 0 && bssgap.svcConns[i].service != 0 && bssgap.svcConns[i].local != 0 &&
            bssgap.svcConns[i].remote != 0 && StarRec_PAL_strcmp(address, bssgap.svcConns[i].address) == 0 &&
            StarRec_PAL_strcmp(service, bssgap.svcConns[i].service) == 0 &&
            StarRec_PAL_strcmp(local, bssgap.svcConns[i].local) == 0 &&
            StarRec_PAL_strcmp(remote, bssgap.svcConns[i].remote) == 0) {
            handle = i + 1;
            break;
        }
    }
    return handle;
}
