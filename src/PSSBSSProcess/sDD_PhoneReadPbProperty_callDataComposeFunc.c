/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int PbType_toStr(int storage, const char **out) __asm__("FUN_08089bc4");

extern const char msg_invalid_param[] __asm__("s_08290f8c");
extern const char msg_toStr_failed[] __asm__("s_08290fe0");
extern const char key_phonebook[] __asm__("s_0829103c");
extern const char msg_append_failed[] __asm__("s_08291048");

struct DDReq {
    void *owner;
    int storage;
};

int sDD_PhoneReadPbProperty_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_08083ef8");

int sDD_PhoneReadPbProperty_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct DDReq *pReq = pData;
    int ret = 0;
    register int busy asm ("r11");

    asm ("" : "=r" (busy));
    const char *str = 0;

    if (pReq == 0)
        ret = 2;
    else if (pReq->owner == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_invalid_param);
    } else if (PbType_toStr(pReq->storage, &str) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_toStr_failed);
    } else if (({ int r_ = GCFStruct_AppendIdentFV(pCallGCFStruct, key_phonebook, str); asm volatile ("" : : "r" (busy)); r_; }) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_append_failed);
    }
    return ret;
}
