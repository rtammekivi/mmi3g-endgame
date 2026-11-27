/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
    int pad[2];
};

struct BssGap {
    void *owner;
    char pad04[0x54 - 0x04];
    struct BssGapCall sendData;
    struct BssGapCall open;
    struct BssGapCall close;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_sd_invalid[] __asm__("s_0835e104");
extern const char s_sd_common[] __asm__("s_0835e128");
extern const char s_op_invalid[] __asm__("s_0835e150");
extern const char s_op_stop[] __asm__("s_0835e170");
extern const char s_op_common[] __asm__("s_0835e194");
extern const char s_cl_invalid[] __asm__("s_0835e1b8");
extern const char s_cl_stop[] __asm__("s_0835e1d8");
extern const char s_cl_common[] __asm__("s_0835e200");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespSendData(const char *error) __asm__("FUN_081aa52c");
int BssGap_RespOpen(const char *error) __asm__("FUN_081aa58c");
int BssGap_RespClose(const char *error) __asm__("FUN_081aa628");

int BssGap_RespSendData(const char *error)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (g->sendData.call == 0)
        CDispatcher_SendError2Router(g->owner, s_sd_invalid);
    else if (BssGap_RespCommon(&g->sendData, error) == 0)
        CDispatcher_SendError2Router(g->owner, s_sd_common);
    else
        ok = 1;
    return ok;
}

int BssGap_RespOpen(const char *error)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (g->open.call == 0)
        CDispatcher_SendError2Router(g->owner, s_op_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(g->open.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_op_stop);
    else if (BssGap_RespCommon(&bssgap.open, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_op_common);
    else
        ok = 1;
    return ok;
}

int BssGap_RespClose(const char *error)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (g->close.call == 0)
        CDispatcher_SendError2Router(g->owner, s_cl_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(g->close.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_cl_stop);
    else if (BssGap_RespCommon(&bssgap.close, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_cl_common);
    else
        ok = 1;
    return ok;
}
