/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");

extern const char msg_invalid_param[] __asm__("s_082ba358");
extern const char key_value[] __asm__("s_082b92ac");
extern const char msg_append_failed[] __asm__("s_082ba3b0");

struct VCardDynReq {
    void *owner;
    const char *value;
};

int sVCardDyn_BssOppClientConnect_callDataCompFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0809f520");

int sVCardDyn_BssOppClientConnect_callDataCompFunc(void *pCallGCFStruct, void *pData)
{
    struct VCardDynReq *pReq = pData;
    int ret = 0;

    if (pReq == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_invalid_param);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_value, pReq->value) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_append_failed);
    }
    return ret;
}
