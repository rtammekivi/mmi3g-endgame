/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0x288 - 0x04];
    struct BssGapCall devAdd;
    char devAddAddr[28];
    struct BssGapCall devRemove;
    char devRemoveAddr[28];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_da_invalid[] __asm__("s_0835e7f4");
extern const char s_da_stop[] __asm__("s_0835e818");
extern const char s_da_common[] __asm__("s_0835e844");
extern const char s_dr_invalid[] __asm__("s_0835e86c");
extern const char s_dr_stop[] __asm__("s_0835e894");
extern const char s_dr_common[] __asm__("s_0835e8c0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespDeviceAdd(const char *error) __asm__("FUN_081aab94");
int BssGap_RespDeviceRemove(const char *error) __asm__("FUN_081aac3c");

int BssGap_RespDeviceAdd(const char *error)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (g->devAdd.call == 0)
        CDispatcher_SendError2Router(g->owner, s_da_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(g->devAdd.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_da_stop);
    else if (BssGap_RespCommon(&bssgap.devAdd, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_da_common);
    else {
        bssgap.devAddAddr[0] = 0;
        ok = 1;
    }
    return ok;
}

int BssGap_RespDeviceRemove(const char *error)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (g->devRemove.call == 0)
        CDispatcher_SendError2Router(g->owner, s_dr_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(g->devRemove.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_dr_stop);
    else if (BssGap_RespCommon(&bssgap.devRemove, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dr_common);
    else {
        bssgap.devRemoveAddr[0] = 0;
        ok = 1;
    }
    return ok;
}
