/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0xa4 - 0x04];
    struct BssGapCall localName;
};

extern struct BssGap bssgap __asm__("d_083b7075+0xedf");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char msg_invalid[] __asm__("s_0835e224");
extern const char msg_name[] __asm__("s_0835e24c");
extern const char msg_common[] __asm__("s_0835e278");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespLocalNameSet(const char *error) __asm__("FUN_081aa6c4");

int BssGap_RespLocalNameSet(const char *error)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (g->localName.call == 0)
        CDispatcher_SendError2Router(g->owner, msg_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(g->localName.timer) == 0)
        CDispatcher_SendError2Router(g->owner, msg_name);
    else if (BssGap_RespCommon(&bssgap.localName, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, msg_common);
    else
        ok = 1;
    return ok;
}
