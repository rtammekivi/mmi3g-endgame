/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int objectId;
    int deviceId;
    int objectTypeId;
    int hashcode;
    char timestamp[20];
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int OAResult_toStr(int v, const char **out) __asm__("FUN_080c0bc4");

extern const char str_systemError[] __asm__("s_0827a5f8");
extern const char msg_invalidOA[] __asm__("s_0827a664");
extern const char msg_invalidResp[] __asm__("s_0827a6a4");
extern const char msg_resultStr[] __asm__("s_0827a6f0");
extern const char key_deviceId[] __asm__("s_0827a740");
extern const char msg_appendDeviceId[] __asm__("s_0827a74c");
extern const char key_objectTypeId[] __asm__("s_0827a79c");
extern const char msg_appendObjectTypeId[] __asm__("s_0827a7ac");
extern const char key_hashcode[] __asm__("s_0827a804");
extern const char msg_appendHashcode[] __asm__("s_0827a810");
extern const char key_timestamp[] __asm__("s_0827a860");
extern const char msg_appendTimestamp[] __asm__("s_0827a86c");
extern const char str_result[] __asm__("s_0827a5f0");
extern const char msg_appendResult[] __asm__("s_0827a8c0");
extern const char msg_send[] __asm__("s_0827a914");

int sOA_Object_Get_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_0807023c");

int sOA_Object_Get_SysCallResp(struct OA_sysCall *pData)
{
    int ret;
    const char *resultStr = str_systemError;

    if (pData == 0) {
        ret = 1;
    } else if (pData->pOA == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidOA);
    } else if (pData->pRespGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidResp);
    } else {
        if (OAResult_toStr(pData->result, &resultStr) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_resultStr);
        }
        if (GCFStruct_AppendIntFV(pData->pRespGCFStruct, key_deviceId, pData->deviceId) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendDeviceId);
        }
        if (GCFStruct_AppendIntFV(pData->pRespGCFStruct, key_objectTypeId, pData->objectTypeId) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendObjectTypeId);
        }
        if (GCFStruct_AppendIntFV(pData->pRespGCFStruct, key_hashcode, pData->hashcode) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendHashcode);
        }
        if (GCFStruct_AppendStringFV(pData->pRespGCFStruct, key_timestamp, pData->timestamp) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendTimestamp);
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
