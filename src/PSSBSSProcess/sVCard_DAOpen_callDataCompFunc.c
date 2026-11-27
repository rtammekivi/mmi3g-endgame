/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char msg_badParam[] __asm__("s_08244c90");
extern const char key_commInstName[] __asm__("s_08244cd8");
extern const char msg_appendNameFailed[] __asm__("s_08244ce8");
extern const char key_handle[] __asm__("s_08244ab0");
extern const char msg_appendHandleFailed[] __asm__("s_08244d3c");
extern const char key_service[] __asm__("s_08244d88");
extern const char msg_appendServiceFailed[] __asm__("s_08244d90");

struct DAOpen_req {
    void *owner;
    const char *commInstName;
    int handle;
    const char *service;
};

int sVCard_DAOpen_callDataCompFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0804e6ec");

int sVCard_DAOpen_callDataCompFunc(void *pCallGCFStruct, void *pData)
{
    struct DAOpen_req *pReq = pData;
    int ret = 0;

    if (pReq == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_badParam);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_commInstName, pReq->commInstName) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_appendNameFailed);
    } else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_handle, pReq->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_appendHandleFailed);
    } else if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_service, pReq->service) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_appendServiceFailed);
    }
    return ret;
}
