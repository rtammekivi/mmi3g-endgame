/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
};

struct DDReq {
    struct DD *dd;
    const char *instance;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");

extern const char msg_invalid_param[] __asm__("s_08297038");
extern const char key_instance[] __asm__("s_08297098");
extern const char msg_append_failed[] __asm__("s_082970a4");

int sDD_PhoneCtrlGetInstanceProperties_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_08088b38");

int sDD_PhoneCtrlGetInstanceProperties_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct DDReq *pReq = pData;
    int ret = 0;

    if (pReq == 0)
        ret = 2;
    else if (pReq->dd == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_invalid_param);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_instance, pReq->instance) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_append_failed);
    }
    return ret;
}
