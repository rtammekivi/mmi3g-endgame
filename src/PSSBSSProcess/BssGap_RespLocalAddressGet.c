/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0x94 - 0x04];
    struct BssGapCall localAddr;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_empty[] __asm__("s_0835b3c0");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_la_stop[] __asm__("s_0835ee58");
extern const char s_la_invalid[] __asm__("s_0835ee88");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_la_append[] __asm__("s_0835eebc");
extern const char s_la_common[] __asm__("s_0835ef14");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespLocalAddressGet(const char *error, const char *address) __asm__("FUN_081ab214");

int BssGap_RespLocalAddressGet(const char *error, const char *address)
{
    int ok = 0;

    if (address == 0)
        address = s_empty;
    if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(bssgap.localAddr.timer) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_la_stop);
    else if (bssgap.localAddr.call == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_la_invalid);
    else if (GCFStruct_AppendStringFV(bssgap.localAddr.call, s_address, address) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_la_append);
    else if (BssGap_RespCommon(&bssgap.localAddr, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_la_common);
    else
        ok = 1;
    return ok;
}
