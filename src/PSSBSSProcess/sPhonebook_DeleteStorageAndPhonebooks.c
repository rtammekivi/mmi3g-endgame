/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PbPhonebookData {
    int f00;
    int f04;
    int state;
    int f0c[6];
};

struct Phonebook {
    void *owner;
    char pad04[0x38c - 0x04];
    int dbHandle;
    char pad390[0x394 - 0x390];
    int mergeHandle;
    char pad398[0x3f4 - 0x398];
    struct PbPhonebookData phonebooks[13];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_RemoveAll(void *a) __asm__("FUN_080473dc");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int PB_DataBasePluginExec_Call(struct Phonebook *m, int handle, int id, int cmd, void *params, void *results)
    __asm__("FUN_0805b2c4");
int PbType_toStr(int type, const char **str) __asm__("FUN_0805c570");

extern const char msg_paramInitFailed[] __asm__("s_0824c428");
extern const char msg_resultInitFailed[] __asm__("s_0824c484");
extern const char msg_addDevIdFailed[] __asm__("s_0824c4e4");
extern const char msg_addSimIdFailed[] __asm__("s_0824c53c");
extern const char msg_mergeRemoveFailed[] __asm__("s_0824c594");
extern const char msg_paramRemoveAllFailed[] __asm__("s_0824c610");
extern const char msg_resultRemoveAllFailed[] __asm__("s_0824c674");
extern const char msg_baseRemoveStorageFailed[] __asm__("s_0824c6d8");
extern const char msg_mtParamRemoveAllFailed[] __asm__("s_0824c750");
extern const char msg_mtResultRemoveAllFailed[] __asm__("s_0824c7a0");
extern const char msg_typeFailed[] __asm__("s_0824c7f0");
extern const char msg_addTypeFailed[] __asm__("s_0824c848");
extern const char msg_baseRemovePhonebookFailed[] __asm__("s_0824c8a8");

int sPhonebook_DeleteStorageAndPhonebooks(struct Phonebook *pb, const char *devId, const char *simId)
    __asm__("FUN_0805326c");

int sPhonebook_DeleteStorageAndPhonebooks(struct Phonebook *pb, const char *devId, const char *simId)
{
    void *params = 0;
    void *results = 0;
    const char *type = 0;
    int ret = 1;
    unsigned int i = 0;
    int empty = 1;

    if (pb == 0)
        ret = 5;
    else if (GCFStrArray_Init(&params) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_paramInitFailed);
    } else if (GCFStrArray_Init(&results) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_resultInitFailed);
    } else if (GCFStrArray_Add(params, devId) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_addDevIdFailed);
    } else if (GCFStrArray_Add(params, simId) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_addSimIdFailed);
    } else if (PB_DataBasePluginExec_Call(pb, pb->mergeHandle, -1, 12, params, results) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_mergeRemoveFailed);
    } else {
        for (i = 0; (i < 13) & (empty == 1); i++) {
            if (pb->phonebooks[i].state == 0)
                empty = 0;
        }
        if (empty == 1) {
            if (GCFStrArray_RemoveAll(params) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(pb->owner, msg_paramRemoveAllFailed);
            } else if (GCFStrArray_RemoveAll(results) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(pb->owner, msg_resultRemoveAllFailed);
            } else if (GCFStrArray_Add(params, devId) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(pb->owner, msg_addDevIdFailed);
            } else if (GCFStrArray_Add(params, simId) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(pb->owner, msg_addSimIdFailed);
            } else if (PB_DataBasePluginExec_Call(pb, pb->dbHandle, -1, 14, params, results) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(pb->owner, msg_baseRemoveStorageFailed);
            }
        }
        if (ret == 1) {
            for (i = 0; (i < 13) & (ret == 1); i++) {
                if (pb->phonebooks[i].state == 1) {
                    if (GCFStrArray_RemoveAll(params) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(pb->owner, msg_mtParamRemoveAllFailed);
                    } else if (GCFStrArray_RemoveAll(results) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(pb->owner, msg_mtResultRemoveAllFailed);
                    } else if (GCFStrArray_Add(params, devId) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(pb->owner, msg_addDevIdFailed);
                    } else if (GCFStrArray_Add(params, simId) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(pb->owner, msg_addSimIdFailed);
                    } else if (PbType_toStr(i, &type) == 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(pb->owner, msg_typeFailed);
                    } else if (GCFStrArray_Add(params, type) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(pb->owner, msg_addTypeFailed);
                    } else if (PB_DataBasePluginExec_Call(pb, pb->dbHandle, -1, 15, params, results) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(pb->owner, msg_baseRemovePhonebookFailed);
                    }
                }
            }
        }
    }
    if (params != 0)
        GCFStrArray_DeInit(&params);
    if (results != 0)
        GCFStrArray_DeInit(&results);
    return ret;
}
