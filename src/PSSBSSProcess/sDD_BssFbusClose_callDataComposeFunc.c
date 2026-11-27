/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");

extern const char msg_invalid_param[] __asm__("s_08293f34");
extern const char key_value[] __asm__("s_0829232c");
extern const char msg_append_failed[] __asm__("s_08293f84");

struct DDReq {
    void *owner;
    int value;
};

int sDD_BssFbusClose_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_080864b8");

int sDD_BssFbusClose_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct DDReq *pReq = pData;
    int ret = 0;

    if (pReq == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_invalid_param);
    } else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_value, pReq->value) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_append_failed);
    }
    return ret;
}
