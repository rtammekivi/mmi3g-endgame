/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int PbType_toStr(int storage, const char **out) __asm__("FUN_08089bc4");

extern const char key_phonebook[] __asm__("s_0829103c");
extern const char key_firstIndex[] __asm__("s_0829129c");
extern const char key_lastIndex[] __asm__("s_08291310");

struct DDReq {
    int storage;
    int first;
    int last;
};

int sDD_PhoneReadPhonebookEntry_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_08084510");

int sDD_PhoneReadPhonebookEntry_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct DDReq *pReq = pData;
    int ret = 0;
    const char *str = 0;

    if (pCallGCFStruct == 0)
        ret = 2;
    else if (pReq == 0)
        ret = 2;
    else if (PbType_toStr(pReq->storage, &str) != 0)
        ret = 1;
    else if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_phonebook, str) != 0)
        ret = 1;
    else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_firstIndex, pReq->first) != 0)
        ret = 1;
    else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_lastIndex, pReq->last) != 0)
        ret = 1;
    return ret;
}
