/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int PhoneSmsStorage_toStr(int v, const char **out) __asm__("FUN_08097ab8");

extern const char key_index[] __asm__("s_082ab17c");
extern const char key_storage[] __asm__("s_082aadc8");

struct SMSReq {
    int index;
    int storage;
};

int sSMS_PhoneSMSPeekDetail_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_08095844");

int sSMS_PhoneSMSPeekDetail_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct SMSReq *pReq = pData;
    int ret = 0;
    const char *storage = 0;

    if (pCallGCFStruct == 0)
        ret = 2;
    else if (pReq == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_index, pReq->index) != 0)
        ret = 1;
    else if (PhoneSmsStorage_toStr(pReq->storage, &storage) != 0)
        ret = 1;
    else if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_storage, storage) != 0)
        ret = 1;
    return ret;
}
