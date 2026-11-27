/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssOppClientConnect_resp {
    void *owner;
    int result;
    int *handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int BssOppclient_fromStr(const char *s, int *out) __asm__("FUN_080a0970");
int sVCardDyn_BssOppClientConnect_respDataDecompFunc(void *gcf, void *arg) __asm__("FUN_0809f57c");

extern const char msg_invalidParam[] __asm__("s_082ba41c");
extern const char id_result[] __asm__("s_082b8378");
extern const char msg_resultFailed[] __asm__("s_082ba474");
extern const char msg_resultIdFailed[] __asm__("s_082ba4e0");
extern const char id_handle[] __asm__("s_082b86ac");
extern const char msg_handleFailed[] __asm__("s_082ba544");

int sVCardDyn_BssOppClientConnect_respDataDecompFunc(void *gcf, void *arg)
{
    struct BssOppClientConnect_resp *resp = arg;
    int ret = 0;
    const char *ident = 0;
    int *handle = 0;

    if (resp == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_invalidParam);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultFailed);
    } else if (BssOppclient_fromStr(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    } else if (GCFStruct_GetInteger(gcf, id_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_handleFailed);
    } else
        *resp->handle = *handle;
    return ret;
}
