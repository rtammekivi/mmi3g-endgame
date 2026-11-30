/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCResp {
    void *owner;
    int handle;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int BssOppserver_fromStr(const char *s, int *out) __asm__("FUN_080a07a0");

extern const char msg_invalid[] __asm__("s_082b9320");
extern const char key_handle[] __asm__("s_082b86ac");
extern const char msg_handle[] __asm__("s_082b9378");
extern const char key_result[] __asm__("s_082b8378");
extern const char msg_result[] __asm__("s_082b93e4");
extern const char msg_resultId[] __asm__("s_082b9450");

int sVCardDyn_BssOppServerAccept_respDataDecompFunc(void *pRespGCFStruct, void *pData) __asm__("FUN_0809ee0c");

int sVCardDyn_BssOppServerAccept_respDataDecompFunc(void *pRespGCFStruct, void *pData)
{
    struct VCResp *pResp = pData;
    int ret = 0;
    const char *result = 0;
    int *handle = 0;

    if (pResp == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pResp->owner, msg_invalid);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_handle);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_result);
    } else if (BssOppserver_fromStr(result, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_resultId);
    } else
        pResp->handle = *handle;
    return ret;
}
