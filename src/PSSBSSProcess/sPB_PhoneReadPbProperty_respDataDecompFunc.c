/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB_pbProperties {
    int used;
    int total;
    int firstIndex;
    int lastIndex;
};

struct PB_propertyResp {
    void *owner;
    struct PB_pbProperties *pProperties;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_0805c538");

extern const char msg_badGcf[] __asm__("s_08252680");
extern const char key_result[] __asm__("s_082526d4");
extern const char msg_result[] __asm__("s_082526dc");
extern const char msg_resultId[] __asm__("s_08252740");
extern const char key_used[] __asm__("s_08252798");
extern const char msg_used[] __asm__("s_082527a0");
extern const char key_total[] __asm__("s_08252800");
extern const char msg_total[] __asm__("s_08252808");
extern const char key_firstIndex[] __asm__("s_08252868");
extern const char msg_firstIndex[] __asm__("s_08252874");
extern const char key_lastIndex[] __asm__("s_082528dc");
extern const char msg_lastIndex[] __asm__("s_082528e8");

int sPB_PhoneReadPbProperty_respDataDecompFunc(void *pRespGCFStruct, struct PB_propertyResp *pResp) __asm__("FUN_08058aa4");

int sPB_PhoneReadPbProperty_respDataDecompFunc(void *pRespGCFStruct, struct PB_propertyResp *pResp)
{
    int ret = 0;
    int busy;
    const char *ident = 0;
    int *used = 0;
    int *total = 0;
    int *firstIndex = 0;
    int *lastIndex = 0;

    asm ("" : "=r" (busy));
    if (pResp == 0)
        ret = 2;
    else if (pResp->owner == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pResp->owner, msg_badGcf);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_result);
    } else if (PhoneResult_fromStr(ident, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_resultId);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_used, &used) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_used);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_total, &total) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_total);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_firstIndex, &firstIndex) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_firstIndex);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_lastIndex, &lastIndex) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_lastIndex);
    } else {
        pResp->pProperties->used = *used;
        pResp->pProperties->total = *total;
        pResp->pProperties->firstIndex = *firstIndex;
        pResp->pProperties->lastIndex = *lastIndex;
        asm volatile ("" : : "r" (busy));
    }
    return ret;
}
