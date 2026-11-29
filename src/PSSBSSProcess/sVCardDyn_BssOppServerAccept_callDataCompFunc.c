/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCReq {
    void *owner;
    char address[18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");

extern const char msg_invalid_param[] __asm__("s_082b9254");
extern const char key_address[] __asm__("s_082b92ac");
extern const char msg_append_failed[] __asm__("s_082b92b4");

int sVCardDyn_BssOppServerAccept_callDataCompFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0809edac");

int sVCardDyn_BssOppServerAccept_callDataCompFunc(void *pCallGCFStruct, void *pData)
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
        CDispatcher_SendError2Router(pReq->owner, msg_append_failed);
    }
    return ret;
}
