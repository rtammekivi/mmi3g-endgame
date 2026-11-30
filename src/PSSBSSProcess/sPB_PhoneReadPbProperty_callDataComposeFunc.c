/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int PbType_toStr(int v, const char **out) __asm__("FUN_0805c570");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char msg_noCall[] __asm__("s_08252558");
extern const char msg_typeFailed[] __asm__("s_082525ac");
extern const char key_phonebook[] __asm__("s_08252608");
extern const char msg_appendFailed[] __asm__("s_08252614");

struct PBReadPropertyReq {
    void *owner;
    int type;
};

int sPB_PhoneReadPbProperty_callDataComposeFunc(void *pCallGCFStruct, void *pData)
    __asm__("FUN_08058a10");

int sPB_PhoneReadPbProperty_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct PBReadPropertyReq *pReq = pData;
    void *p = pData;
    int ret = 0;
    const char *str = 0;

    if (pReq == 0)
        ret = 2;
    if (pReq->owner == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_noCall);
    } else if (PbType_toStr(pReq->type, &str) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_typeFailed);
    } else if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_phonebook, str) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(*(void **)p, msg_appendFailed);
    }
    return ret;
}
