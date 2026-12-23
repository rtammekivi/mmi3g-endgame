#include "scp.h"

typedef struct SetCall {
    int messageType;
} SetCall;

typedef struct ScfFile {
    int a0[9];
    void *keys;
} ScfFile;

typedef struct ScfKey {
    int a0;
    char *info;
} ScfKey;

typedef struct SetSvc {
    void *disp;
    int a4;
    void *files;
} SetSvc;

extern const char scfOk[] __asm__("d_0004a644") __attribute__((visibility("hidden")));
extern const char scfError[] __asm__("d_0004a5e8") __attribute__((visibility("hidden")));
extern const char scfInvalidValue[] __asm__("d_0004a7a8") __attribute__((visibility("hidden")));
extern const char scfInvalidFile[] __asm__("d_0004a7c4") __attribute__((visibility("hidden")));
extern const char fileNameKey[] __asm__("d_0004a79c") __attribute__((visibility("hidden")));
extern const char emptyText[] __asm__("d_0004aabc") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_InitFV(void **fv, const char *name);
int GCFStruct_setFVValueString(void *fv, const char *value);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_GetString(SetCall *call, const char *name, char **value);
int StarRec_LL_init(void **list);
int StarRec_LL_deInit(void **list);
int StarRec_LL_addFirst(void *list, void *item);
int StarRec_LL_search(void *list, void *found, const char *key, int (*cmp)());
int sSCFService_CmpFileName() __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, void *list) __asm__("FUN_000257c8");
int sSCFService_GetKeyInfoCallback(SetSvc *s, SetCall *call) __asm__("FUN_000269c0");

int sSCFService_GetKeyInfoCallback(SetSvc *s, SetCall *call)
{
    const char *status = scfOk;
    int ret = 0;
    void *fv = NULL;
    void *list = NULL;
    char *name = NULL;
    char *keyName = NULL;
    ScfFile *file = NULL;
    ScfKey *key = NULL;
    SetSvc *d;
    int r;

    if (s == NULL) {
        ret = 1;
    } else if (d = s, call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_GetKeyInfoCallback(): invalid message.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_GetKeyInfoCallback(): invalid message type.");
        ret = 1;
    } else if (GCFStruct_InitFV(&fv, "key_info") != 0) {
        CDispatcher_SendError2Router(d->disp, "sSCFService_GetKeyInfoCallback(): GCFStruct_InitFV() failed.");
        ret = 1;
    } else if (GCFStruct_setFVValueString(fv, emptyText) != 0) {
        CDispatcher_SendError2Router(d->disp, "sSCFService_GetKeyInfoCallback(): GCFStruct_setFVValueString() failed.");
        GCFStruct_FreeFV(fv);
        ret = 1;
    } else {
        if (StarRec_LL_init(&list) != 0) {
            CDispatcher_SendError2Router(d->disp, "sSCFService_GetKeyInfoCallback(): StarRec_LL_init() failed.");
            ret = 1;
        } else if (StarRec_LL_addFirst(list, fv) != 0) {
            CDispatcher_SendError2Router(d->disp, "sSCFService_GetKeyInfoCallback(): StarRec_LL_addFirst() failed.");
            ret = 1;
        } else if (GCFStruct_GetString(call, fileNameKey, &name) != 0 ||
                   GCFStruct_GetString(call, "key_name", &keyName) != 0) {
            status = scfInvalidValue;
        } else {
            r = StarRec_LL_search(d->files, &file, name, sSCFService_CmpFileName);
            if (r != 0) {
                if (r == 3) {
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(d->disp,
                                                 "sSCFService_GetKeyInfoCallback(): StarRec_LL_search() failed.");
                    ret = 1;
                }
            } else {
                r = StarRec_LL_search(file->keys, &key, keyName, sSCFService_CmpFileName);
                if (r != 0) {
                    if (r == 3) {
                        status = scfInvalidValue;
                    } else {
                        CDispatcher_SendError2Router(
                            d->disp, "sSCFService_GetKeyInfoCallback(): StarRec_LL_search() failed.");
                        ret = 1;
                    }
                } else if (GCFStruct_setFVValueString(fv, key->info) != 0) {
                    CDispatcher_SendError2Router(
                        d->disp, "sSCFService_GetKeyInfoCallback(): GCFStruct_setFVValueString() failed.");
                    ret = 1;
                }
            }
        }
        if (ret != 0) {
            status = scfError;
        }
        if (sSCFService_SendGCFResp(d, call, "get_key_info_error", status, list) != 0) {
            CDispatcher_SendError2Router(d->disp,
                                         "sSCFService_GetKeyInfoCallback(): sSCFService_SendGCFResp() failed.");
            ret = 1;
            GCFStruct_FreeFV(fv);
        }
        if (list != NULL) {
            if (StarRec_LL_deInit(&list) != 0) {
                CDispatcher_SendError2Router(d->disp,
                                             "sSCFService_GetKeyInfoCallback(): StarRec_LL_deInit() failed.");
                ret = 1;
            }
        }
    }
    return ret;
}
