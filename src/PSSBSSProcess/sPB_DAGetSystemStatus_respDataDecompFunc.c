/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaClose_resp {
    void *owner;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int DaStatus_fromStr(const char *s, int *out) __asm__("FUN_0805c6dc");
int sPB_DAGetSystemStatus_respDataDecompFunc(void *gcf, struct MediaClose_resp *resp) __asm__("FUN_0805babc");

extern const char msg_decompBadGcf[] __asm__("s_08256e00");
extern const char id_result[] __asm__("s_08256e50");
extern const char msg_resultFailed[] __asm__("s_08256e58");
extern const char msg_resultIdFailed[] __asm__("s_08256eac");

int sPB_DAGetSystemStatus_respDataDecompFunc(void *gcf, struct MediaClose_resp *resp)
{
    int ret = 0;
    int busy;
    const char *ident = 0;

    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_decompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultFailed);
    } else if (DaStatus_fromStr(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
