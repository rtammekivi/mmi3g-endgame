/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PbData {
    char data[0x24];
};

struct PbStorageDataV2 {
    int f[2];
};

struct Phonebook {
    void *owner;
    char pad004[0xa8 - 0x004];
    int maxEntries;
    int maxPhonebooks;
    int syncSimToPhone;
    int deleteOnConnect;
    char devId[0xd0 - 0xb8];
    unsigned int flags;
    char pad0d4[0x38c - 0x0d4];
    int dbHandle;
    char pad390[0x394 - 0x390];
    int mergeHandle;
    char storagePbs[7][13];
    char pad3f3[0x3f4 - 0x3f3];
    struct PbData simPbData[13];
    struct PbData phonePbData[13];
    struct PbStorageDataV2 storages[7];
};

struct PB_vcardEntry {
    struct Phonebook *m;
    char address[20];
    int status;
    int index;
    char name[256];
    char number[64];
    int category;
    int numberType;
    char sound[256];
    int class_;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int GCFStrArray_RemoveAll(void *a) __asm__("FUN_080473dc");
int GCFStrArray_GetAsInteger(void *a, int idx, int *v) __asm__("FUN_08046df4");
int Phonebook_GetControlMode(struct Phonebook *m) __asm__("FUN_08053858");
int sPhonebook_StorageDataV2Reset(struct Phonebook *pb, struct PbStorageDataV2 *sd) __asm__("FUN_080530f0");
int sPhonebook_CheckIncomingFilter(struct Phonebook *pb, void *e) __asm__("FUN_08053128");
int sPhonebook_GetPhonebookSize(struct Phonebook *m, int id, int *size) __asm__("FUN_08053174");
int PB_Availability_EventV2(struct Phonebook *m, int value) __asm__("FUN_080595a4");
int PB_DataBasePluginExec_Call(struct Phonebook *m, int handle, int id, int cmd, void *params, void *results)
    __asm__("FUN_0805b2c4");
int PbCat_toStr(int v, const char **out) __asm__("FUN_0805c4c8");
int PbType_toStr(int type, const char **str) __asm__("FUN_0805c570");

extern const char str_default[] __asm__("s_0824cee0");
extern const char msg_ignored[] __asm__("s_0824d184");
extern const char msg_delParamInitFailed[] __asm__("s_0824d1e0");
extern const char msg_delResultInitFailed[] __asm__("s_0824d230");
extern const char msg_delDevIdFailed[] __asm__("s_0824d280");
extern const char msg_delSimIdFailed[] __asm__("s_0824d2cc");
extern const char msg_delExecFailed[] __asm__("s_0824d318");
extern const char msg_filtered[] __asm__("s_0824d388");
extern const char msg_paramInitFailed[] __asm__("s_0824d3ec");
extern const char msg_resultInitFailed[] __asm__("s_0824d450");
extern const char msg_typeStringFailed[] __asm__("s_0824d4b4");
extern const char msg_addFailed[] __asm__("s_0824d514");
extern const char msg_execFailed[] __asm__("s_0824d56c");
extern const char msg_getIntFailed[] __asm__("s_0824d5d0");
extern const char msg_sizeFailed[] __asm__("s_0824d630");
extern const char msg_limit[] __asm__("s_0824d694");
extern const char msg_removeAllFailed[] __asm__("s_0824d6f0");
extern const char msg_addIndexFailed[] __asm__("s_0824d74c");
extern const char msg_addNameFailed[] __asm__("s_0824d7b0");
extern const char msg_addNumberFailed[] __asm__("s_0824d80c");
extern const char msg_addNumberTypeFailed[] __asm__("s_0824d868");
extern const char msg_categoryStringFailed[] __asm__("s_0824d8d4");
extern const char msg_addCategoryFailed[] __asm__("s_0824d92c");
extern const char msg_addClassFailed[] __asm__("s_0824d98c");
extern const char msg_addSoundFailed[] __asm__("s_0824d9f0");
extern const char msg_insertFailed[] __asm__("s_0824da4c");
extern const char msg_aborted[] __asm__("s_0824dad0");
extern const char msg_discarded[] __asm__("s_0824db2c");

static int sPhonebook_DeleteStorage(struct Phonebook *pb, const char *pDevId, const char *pSimId)
{
    int ret = 1;
    void *pParamList = 0;
    void *pResultList = 0;

    if (pb == 0)
        ret = 5;
    else if (GCFStrArray_Init(&pParamList) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_delParamInitFailed);
    } else if (GCFStrArray_Init(&pResultList) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_delResultInitFailed);
    } else if (GCFStrArray_Add(pParamList, pDevId) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_delDevIdFailed);
    } else if (GCFStrArray_Add(pParamList, pSimId) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_delSimIdFailed);
    } else if (PB_DataBasePluginExec_Call(pb, pb->mergeHandle, -1, 12, pParamList, pResultList) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_delExecFailed);
    }
    if (pResultList != 0)
        GCFStrArray_DeInit(&pResultList);
    if (pParamList != 0)
        GCFStrArray_DeInit(&pParamList);
    return ret;
}

static void sPhonebook_CopySimToPhone(struct Phonebook *pb)
{
    unsigned int i = 0;
    unsigned int j;

    if (pb != 0)
        for (; i < 7; i++)
            if (pb->storagePbs[i][6] != 0)
                for (j = 0; j < 13; j++)
                    if (pb->storagePbs[i][j] != 0)
                        StarRec_PAL_memcpy(&pb->phonePbData[j], &pb->simPbData[j], sizeof(struct PbData));
}

void PB_GcfMsgMgr_Event_VCardNewPhoneookEntryCB(void *arg, int status) __asm__("FUN_08053b3c");

void PB_GcfMsgMgr_Event_VCardNewPhoneookEntryCB(void *arg, int status)
{
    struct PB_vcardEntry *e = arg;
    void *pParamList = 0;
    void *pResultList = 0;
    unsigned int i = 0;
    const char *typeStr = 0;
    const char *catStr = 0;
    int dbIndex = -1;
    int size = 0;
    int mode;
    int r;

    if (e == 0)
        return;
    if (e->m != 0) {
        if (status == 1) {
            mode = Phonebook_GetControlMode(e->m);
            if (mode - 3U <= 2)
                CDispatcher_SendInfo2Router(e->m->owner, msg_ignored);
            else if (e->status == 2) {
                r = StarRec_PAL_strcmp(e->m->devId, e->address);
                if (mode == 2 && e->m->deleteOnConnect == 1 && r == 0 && (e->m->flags & 2) == 0) {
                    if (sPhonebook_DeleteStorage(e->m, e->address, str_default) == 1) {
                        for (i = 0; i < 7; i++)
                            if (e->m->storagePbs[i][6] == 1)
                                sPhonebook_StorageDataV2Reset(e->m, &e->m->storages[i]);
                        PB_Availability_EventV2(e->m, 0);
                        PB_Availability_EventV2(e->m, 1);
                        if (e->m->syncSimToPhone == 1)
                            sPhonebook_CopySimToPhone(e->m);
                    }
                }
            } else {
                if (sPhonebook_CheckIncomingFilter(e->m, &e->index) != 1)
                    CDispatcher_SendInfo2Router(e->m->owner, msg_filtered);
                else if (GCFStrArray_Init(&pParamList) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_paramInitFailed);
                else if (GCFStrArray_Init(&pResultList) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_resultInitFailed);
                else if (GCFStrArray_Add(pParamList, e->address) != 0 || GCFStrArray_Add(pParamList, str_default) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_addFailed);
                else if (PbType_toStr(6, &typeStr) == 1)
                    CDispatcher_SendError2Router(e->m->owner, msg_typeStringFailed);
                else if (GCFStrArray_Add(pParamList, typeStr) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_addFailed);
                else if (PB_DataBasePluginExec_Call(e->m, e->m->dbHandle, -1, 8, pParamList, pResultList) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_execFailed);
                else if (GCFStrArray_GetAsInteger(pResultList, 0, &dbIndex) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_getIntFailed);
                else if (sPhonebook_GetPhonebookSize(e->m, dbIndex, &size) != 1)
                    CDispatcher_SendError2Router(e->m->owner, msg_sizeFailed);
                else if (e->m->maxEntries * e->m->maxPhonebooks <= size)
                    CDispatcher_SendInfo2Router(e->m->owner, msg_limit);
                else if (GCFStrArray_RemoveAll(pParamList) != 0 || GCFStrArray_RemoveAll(pResultList) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_removeAllFailed);
                else if (GCFStrArray_AddByInteger(pParamList, e->index) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_addIndexFailed);
                else if (GCFStrArray_Add(pParamList, e->name) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_addNameFailed);
                else if (GCFStrArray_Add(pParamList, e->number) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_addNumberFailed);
                else if (GCFStrArray_AddByInteger(pParamList, e->numberType) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_addNumberTypeFailed);
                else if (PbCat_toStr(e->category, &catStr) == 1)
                    CDispatcher_SendError2Router(e->m->owner, msg_categoryStringFailed);
                else if (GCFStrArray_Add(pParamList, catStr) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_addCategoryFailed);
                else if (GCFStrArray_AddByInteger(pParamList, e->class_) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_addClassFailed);
                else if (GCFStrArray_Add(pParamList, e->sound) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_addSoundFailed);
                else if (PB_DataBasePluginExec_Call(e->m, e->m->dbHandle, dbIndex, 1, pParamList, pResultList) != 0)
                    CDispatcher_SendError2Router(e->m->owner, msg_insertFailed);
                if (pParamList != 0)
                    GCFStrArray_DeInit(&pParamList);
                if (pResultList != 0)
                    GCFStrArray_DeInit(&pResultList);
            }
        } else if (status == 2)
            CDispatcher_SendInfo2Router(e->m->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(e->m->owner, msg_discarded);
    }
    StarRec_PAL_MemFree(e);
}
