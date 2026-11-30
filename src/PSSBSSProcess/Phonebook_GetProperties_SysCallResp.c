/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
};

struct PbProperties {
    int storage;
    int used;
    int total;
    int access;
    int avail;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int PbResult_toStr(int result, const char **out) __asm__("FUN_0805c490");
int PbStorage_toStr(int v, const char **out) __asm__("FUN_0805c500");
int PbAccess_toStr(int v, const char **out) __asm__("FUN_0805c51c");
int PbAvail_toStr(int v, const char **out) __asm__("FUN_0805c58c");

extern const char msg_invalidReq[] __asm__("s_0825b3a8");
extern const char msg_resultStringFailed[] __asm__("s_0825b3f4");
extern const char id_accessType[] __asm__("s_0825b448");
extern const char msg_initAccessFailed[] __asm__("s_0825b454");
extern const char id_totalSize[] __asm__("s_0825b4b4");
extern const char msg_initTotalFailed[] __asm__("s_0825b4c0");
extern const char id_usedSize[] __asm__("s_0825b520");
extern const char msg_initUsedFailed[] __asm__("s_0825b52c");
extern const char id_availability[] __asm__("s_0825b588");
extern const char msg_initAvailFailed[] __asm__("s_0825b598");
extern const char id_storageType[] __asm__("s_0825a254");
extern const char msg_initStorageFailed[] __asm__("s_0825b5f8");
extern const char msg_invalidProps[] __asm__("s_0825b658");
extern const char msg_storageStringFailed[] __asm__("s_0825b6a4");
extern const char msg_availStringFailed[] __asm__("s_0825b6f8");
extern const char msg_appendIdentListFailed[] __asm__("s_0825b74c");
extern const char msg_appendIntListFailed[] __asm__("s_0825b7a8");
extern const char msg_appendFailed[] __asm__("s_0825b800");
extern const char str_systemError[] __asm__("s_0825a404");
extern const char id_result[] __asm__("s_0825a4b4");
extern const char msg_appendResultFailed[] __asm__("s_0825b854");
extern const char msg_sendFailed[] __asm__("s_0825b8b0");

int Phonebook_GetProperties_SysCallResp(struct Phonebook *pb, void *req, int result, struct PbProperties *props,
                                        unsigned int count) __asm__("FUN_0805d608");

int Phonebook_GetProperties_SysCallResp(struct Phonebook *pb, void *req, int result, struct PbProperties *props,
                                        const unsigned int count)
{
    int ret = 0;
    const char *str = 0;
    const char *resultStr = 0;
    void *access = 0;
    void *avail = 0;
    void *total = 0;
    void *used = 0;
    void *storage = 0;
    unsigned int i;
    struct PbProperties *p;

    if (pb == 0)
        ret = 1;
    else if (req == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pb->owner, msg_invalidReq);
    } else {
        if (PbResult_toStr(result, &resultStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_resultStringFailed);
        } else if (GCFStruct_InitListFV(&access, id_accessType) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initAccessFailed);
        } else if (GCFStruct_InitListFV(&total, id_totalSize) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initTotalFailed);
        } else if (GCFStruct_InitListFV(&used, id_usedSize) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initUsedFailed);
        } else if (GCFStruct_InitListFV(&avail, id_availability) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initAvailFailed);
        } else if (GCFStruct_InitListFV(&storage, id_storageType) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initStorageFailed);
        } else {
            if (result == 1) {
                if (props == 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(pb->owner, msg_invalidProps);
                } else {
                    for (i = 0; i < count; i++) {
                        p = &props[i];
                        if (PbStorage_toStr(p->storage, &str) != 0) {
                            i = count;
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_storageStringFailed);
                        } else if (GCFStruct_AppendIdentListFV(storage, str) != 0) {
                            i = count;
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendIdentListFailed);
                        } else if (PbAccess_toStr(p->access, &str) != 0) {
                            i = count;
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_resultStringFailed);
                        } else if (GCFStruct_AppendIdentListFV(access, str) != 0) {
                            i = count;
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendIdentListFailed);
                        } else if (PbAvail_toStr(p->avail, &str) != 0) {
                            i = count;
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_availStringFailed);
                        } else if (GCFStruct_AppendIdentListFV(avail, str) != 0) {
                            i = count;
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendIdentListFailed);
                        } else if (GCFStruct_AppendIntListFV(total, p->total) != 0) {
                            i = count;
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendIntListFailed);
                        } else if (GCFStruct_AppendIntListFV(used, p->used) != 0) {
                            i = count;
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendIntListFailed);
                        }
                    }
                    __asm__ ("" : : "r" (count));
                }
            }
            if (GCFStruct_AppendFV(req, storage) != 0 || GCFStruct_AppendFV(req, access) != 0
                || GCFStruct_AppendFV(req, avail) != 0 || GCFStruct_AppendFV(req, total) != 0
                || GCFStruct_AppendFV(req, used) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(pb->owner, msg_appendFailed);
            }
        }
        if (ret == 1)
            resultStr = str_systemError;
        if (GCFStruct_AppendIdentFV(req, id_result, resultStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_appendResultFailed);
        } else if (CDispatcher_SendGCFStruct2Router(pb->owner, req) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_sendFailed);
        } else
            ret = 0;
    }
    return ret;
}
