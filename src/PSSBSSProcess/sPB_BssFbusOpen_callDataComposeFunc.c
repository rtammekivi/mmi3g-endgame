/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int PB_TransportTypeStr(int type, const char **out) __asm__("FUN_0805c6c0");

extern const char msg_invalid_param[] __asm__("s_08254ed8");
extern const char msg_toStr_failed[] __asm__("s_08254f24");
extern const char key_transport[] __asm__("s_08254f7c");
extern const char msg_append_failed[] __asm__("s_08254f88");

struct PBReq {
    void *owner;
    int transport;
};

int sPB_BssFbusOpen_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0805ab40");

int sPB_BssFbusOpen_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct PBReq *pReq = pData;
    const char *str = 0;
    int ret = 0;
    register int busy asm ("r11");

    asm ("" : "=r" (busy));

    if (pReq == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_invalid_param);
    } else if (PB_TransportTypeStr(pReq->transport, &str) == 1) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_toStr_failed);
    } else if (({ int r_ = GCFStruct_AppendIdentFV(pCallGCFStruct, key_transport, str); asm volatile ("" : : "r" (busy)); r_; }) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_append_failed);
    }
    return ret;
}
