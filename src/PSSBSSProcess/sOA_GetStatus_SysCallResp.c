/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int state;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int OAResult_toStr(int v, const char **out) __asm__("FUN_080c0bc4");
int OAState_toStr(int v, const char **out) __asm__("FUN_080c0be0");
int sOA_GetStatus_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_0806c6e0");

extern const char str_systemError[] __asm__("s_08270730");
extern const char str_notReady[] __asm__("s_08272708");
extern const char msg_invalidOA[] __asm__("s_0827271c");
extern const char msg_invalidResp[] __asm__("s_0827275c");
extern const char msg_resultStr[] __asm__("s_082727a4");
extern const char str_state[] __asm__("s_082727f0");
extern const char msg_appendState[] __asm__("s_082727f8");
extern const char str_result[] __asm__("s_082708b4");
extern const char msg_appendResult[] __asm__("s_08272854");
extern const char msg_send[] __asm__("s_082728a8");

int sOA_GetStatus_SysCallResp(struct OA_sysCall *pData)
{
    int ret;
    const char *resultStr = str_systemError;
    const char *stateStr = str_notReady;

    if (pData == 0) {
        ret = 1;
    } else if (pData->pOA == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidOA);
    } else if (pData->pRespGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidResp);
    } else {
        if (OAResult_toStr(pData->result, &resultStr) == 1) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_resultStr);
        }
        if (OAState_toStr(pData->state, &stateStr) == 1) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_resultStr);
        }
        if (GCFStruct_AppendIdentFV(pData->pRespGCFStruct, str_state, stateStr) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendState);
        }
        if (GCFStruct_AppendIdentFV(pData->pRespGCFStruct, str_result, resultStr) != 0)
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendResult);
        if (CDispatcher_SendGCFStruct2Router(pData->pOA->owner, pData->pRespGCFStruct) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_send);
        } else {
            pData->pRespGCFStruct = 0;
            ret = 0;
        }
    }
    return ret;
}
