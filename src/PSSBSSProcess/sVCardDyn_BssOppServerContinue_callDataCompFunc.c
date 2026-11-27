/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");

extern const char msg_invalid_param[] __asm__("s_082bba30");
extern const char key_value[] __asm__("s_082b86ac");
extern const char msg_append_failed[] __asm__("s_082bba88");

struct VCardDynReq {
    void *owner;
    int value;
};

int sVCardDyn_BssOppServerContinue_callDataCompFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_080a02a4");

int sVCardDyn_BssOppServerContinue_callDataCompFunc(void *pCallGCFStruct, void *pData)
{
    struct VCardDynReq *pReq = pData;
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
