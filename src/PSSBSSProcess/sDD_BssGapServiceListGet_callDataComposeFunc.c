/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DDReq {
    void *owner;
    const char *address;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");

extern const char key_address[] __asm__("s_08292570");
extern const char msg_append_failed[] __asm__("s_08298200");

int sDD_BssGapServiceListGet_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_08089910");

int sDD_BssGapServiceListGet_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct DDReq *pReq = pData;
    int ret = 0;

    if (pCallGCFStruct == 0)
        ret = 2;
    else if (pReq == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_address, pReq->address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_append_failed);
    }
    return ret;
}
