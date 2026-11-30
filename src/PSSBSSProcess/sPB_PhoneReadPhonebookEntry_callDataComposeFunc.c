/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int PbType_toStr(int v, const char **out) __asm__("FUN_0805c570");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");

extern const char key_phonebook[] __asm__("s_08252608");
extern const char key_first_index[] __asm__("s_08252868");
extern const char key_last_index[] __asm__("s_082528dc");

struct PBReadEntryReq {
    int type;
    int first;
    int last;
};

int sPB_PhoneReadPhonebookEntry_callDataComposeFunc(void *pCallGCFStruct, void *pData)
    __asm__("FUN_08059058");

int sPB_PhoneReadPhonebookEntry_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct PBReadEntryReq *pReq = pData;
    int ret = 0;
    const char *str = 0;

    if (pCallGCFStruct == 0)
        ret = 2;
    else if (pData == 0)
        ret = 2;
    else if (PbType_toStr(pReq->type, &str) != 0)
        ret = 1;
    else if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_phonebook, str) != 0)
        ret = 1;
    else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_first_index, pReq->first) != 0)
        ret = 1;
    else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_last_index, pReq->last) != 0)
        ret = 1;
    return ret;
}
