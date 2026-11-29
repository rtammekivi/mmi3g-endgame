/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCReq {
    void *owner;
    int handle;
    char address[18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");

extern const char msg_invalid_param[] __asm__("s_08245040");
extern const char key_address[] __asm__("s_0824508c");
extern const char msg_address[] __asm__("s_08245094");
extern const char key_handle[] __asm__("s_08244ab0");
extern const char msg_handle[] __asm__("s_082450e8");

int sVCard_BssOppAccept_callDataCompFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0804e918");

int sVCard_BssOppAccept_callDataCompFunc(void *pCallGCFStruct, void *pData)
{
    struct VCReq *pReq = pData;
    int ret = 0;

    if (pReq == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_invalid_param);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_address, pReq->address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_address);
    } else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_handle, pReq->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_handle);
    }
    return ret;
}
