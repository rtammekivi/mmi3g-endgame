/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0x58c - 0x04];
    struct BssGapCall svcConnect;
    int svcConnectId;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_sc_invalid[] __asm__("s_0835e9c4");
extern const char s_sc_stop[] __asm__("s_0835e9ec");
extern const char s_sc_common[] __asm__("s_0835ea1c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespServiceConnect(const char *error) __asm__("FUN_081aadf8");

int BssGap_RespServiceConnect(const char *error)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (g->svcConnect.call == 0)
        CDispatcher_SendError2Router(g->owner, s_sc_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(g->svcConnect.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_sc_stop);
    else if (BssGap_RespCommon(&bssgap.svcConnect, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_sc_common);
    else {
        bssgap.svcConnectId = -1;
        ok = 1;
    }
    return ok;
}
