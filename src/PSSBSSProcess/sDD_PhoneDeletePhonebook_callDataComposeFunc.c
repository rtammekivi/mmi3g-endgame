/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
};

struct DDReq {
    struct DD *dd;
    int storage;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int PbType_toStr(int storage, const char **out) __asm__("FUN_08089bc4");

extern const char msg_invalid_param[] __asm__("s_0829635c");
extern const char key_phonebook[] __asm__("s_0829103c");

int sDD_PhoneDeletePhonebook_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0808836c");

int sDD_PhoneDeletePhonebook_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct DDReq *pReq = pData;
    int ret = 0;
    const char *str = 0;

    if (pReq == 0 || pReq->dd == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_invalid_param);
    } else if (PbType_toStr(pReq->storage, &str) != 0 || GCFStruct_AppendIdentFV(pCallGCFStruct, key_phonebook, str) != 0)
        ret = 1;
    return ret;
}
