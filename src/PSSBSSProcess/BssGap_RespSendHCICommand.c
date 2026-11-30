/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0x5f4 - 0x04];
    struct BssGapCall hci;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_empty[] __asm__("s_0835b3c0");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_hci_result[] __asm__("s_083679c8");
extern const char s_rh_stop[] __asm__("s_08367970");
extern const char s_rh_invalid[] __asm__("s_083679a0");
extern const char s_rh_append[] __asm__("s_083679d4");
extern const char s_rh_common[] __asm__("s_08367a2c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespSendHCICommand(const char *error, const char *result) __asm__("FUN_081b12ec");

int BssGap_RespSendHCICommand(const char *error, const char *result)
{
    int ok = 0;

    if (result == 0)
        result = s_empty;
    if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(bssgap.hci.timer) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rh_stop);
    else if (bssgap.hci.call == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rh_invalid);
    else if (GCFStruct_AppendStringFV(bssgap.hci.call, s_hci_result, result) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rh_append);
    else if (BssGap_RespCommon(&bssgap.hci, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rh_common);
    else
        ok = 1;
    return ok;
}
