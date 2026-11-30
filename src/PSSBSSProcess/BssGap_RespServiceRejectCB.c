/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x5b4 - 0x04];
    unsigned int rejectIndex;
};

struct BssGapResultEntry {
    int f00;
    int f04;
    const char *name;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern struct BssGapResultEntry bssgap_results[] __asm__("d_083b5a48");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_result[] __asm__("s_0835d298");
extern const char s_rr_inval_comp[] __asm__("s_083668dc");
extern const char s_rr_inval_resp[] __asm__("s_08366910");
extern const char s_rr_getident[] __asm__("s_08366940");
extern const char s_rr_range[] __asm__("s_08366994");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BssGap_RespServiceReject(const char *error) __asm__("FUN_081ab030");

int BssGap_RespServiceRejectCB(void *comp, void *resp) __asm__("FUN_081b08bc");

int BssGap_RespServiceRejectCB(void *comp, void *resp)
{
    const char *result = 0;

    if (comp == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rr_inval_comp);
    else if (resp == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rr_inval_resp);
    else if (GCFStruct_GetIdentifier(resp, s_result, &result) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_rr_getident);
        BssGap_RespServiceReject(s_GAP_ERROR_DEFAULT);
    } else if (bssgap.rejectIndex > 7) {
        CDispatcher_SendError2Router(bssgap.owner, s_rr_range);
        BssGap_RespServiceReject(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(result, bssgap_results[bssgap.rejectIndex].name) == 0)
        BssGap_RespServiceReject(s_GAP_ERROR_NONE);
    else
        BssGap_RespServiceReject(s_GAP_ERROR_DEFAULT);
    return 0;
}
