/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_hdr[] __asm__("s_08367d00");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_empty[] __asm__("s_0835b3c0");
extern const char s_append[] __asm__("s_08367d3c");
extern const char s_GAP_ERROR_BUSY[] __asm__("s_0835df20");
extern const char s_common[] __asm__("s_08367d90");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_AppendStringFV(void *resp, const char *ident, const char *value) __asm__("FUN_08046764");
int BssGap_RespCommon(void **resp, const char *error) __asm__("FUN_081aa30c");

void BssGap_BusySendHCICommand(void *req) __asm__("FUN_081b16dc");

void BssGap_BusySendHCICommand(void *req)
{
    void *resp = 0;

    if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_hdr);
    else if (GCFStruct_AppendStringFV(resp, s_address, s_empty) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_append);
    else if (BssGap_RespCommon(&resp, s_GAP_ERROR_BUSY) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_common);
}
