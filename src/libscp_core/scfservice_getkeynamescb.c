#include "scp.h"

typedef struct SetCall {
    int messageType;
} SetCall;

typedef struct ScfFile {
    int a0[9];
    void *keys;
} ScfFile;

typedef struct ScfKey {
    char *name;
} ScfKey;

typedef struct SetSvc {
    void *disp;
    int a4;
    void *files;
    unsigned int maxItems;
} SetSvc;

extern const char scfOk[] __asm__("d_0004a644") __attribute__((visibility("hidden")));
extern const char scfError[] __asm__("d_0004a5e8") __attribute__((visibility("hidden")));
extern const char scfInvalidValue[] __asm__("d_0004a7a8") __attribute__((visibility("hidden")));
extern const char scfInvalidFile[] __asm__("d_0004a7c4") __attribute__((visibility("hidden")));
extern const char fileNameKey[] __asm__("d_0004a79c") __attribute__((visibility("hidden")));
extern const char scfMore[] __asm__("d_0004a868") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_AppendStringListFV(void *fv, const char *value);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_GetString(SetCall *call, const char *name, char **value);
int StarRec_LL_init(void **list);
int StarRec_LL_deInit(void **list);
int StarRec_LL_addFirst(void *list, void *item);
int StarRec_LL_getFirst(void *list, void *item);
int StarRec_LL_getNext(void *list, void *item);
int StarRec_LL_search(void *list, void *found, const char *key, int (*cmp)());
int sSCFService_CmpFileName() __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, void *list) __asm__("FUN_000257c8");
int sSCFService_GetKeyNamesCallback(SetSvc *s, SetCall *call) __asm__("FUN_00026710");

int sSCFService_GetKeyNamesCallback(SetSvc *s, SetCall *call)
{
    const char *status = scfOk;
    int ret = 0;
    void *fv = NULL;
    void *list = NULL;
    char *name = NULL;
    ScfFile *file = NULL;
    ScfKey *key = NULL;
    unsigned int count = 0;
    SetSvc *d;
    int rc;

    if (s == NULL) {
        ret = 1;
    } else if (d = s, call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_GetKeyNamesCallback(): invalid message.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_GetKeyNamesCallback(): invalid message type.");
        ret = 1;
    } else if (GCFStruct_InitListFV(&fv, "key_names") != 0) {
        CDispatcher_SendError2Router(d->disp, "sSCFService_GetKeyNamesCallback(): GCFStruct_InitListFV() failed.");
        ret = 1;
    } else {
        if (StarRec_LL_init(&list) != 0) {
            CDispatcher_SendError2Router(d->disp, "sSCFService_GetKeyNamesCallback(): StarRec_LL_init() failed.");
            ret = 1;
        } else if (StarRec_LL_addFirst(list, fv) != 0) {
            CDispatcher_SendError2Router(d->disp, "sSCFService_GetKeyNamesCallback(): StarRec_LL_addFirst() failed.");
            ret = 1;
        } else if (GCFStruct_GetString(call, fileNameKey, &name) != 0) {
            status = scfInvalidValue;
        } else {
            rc = StarRec_LL_search(d->files, &file, name, sSCFService_CmpFileName);
            if (rc != 0) {
                if (rc == 3) {
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(d->disp, "sSCFService_GetKeyNamesCallback(): StarRec_LL_search() failed.");
                    ret = 1;
                }
            } else {
                rc = StarRec_LL_getFirst(file->keys, &key);
                if (rc != 0) {
                    if (rc != 3) {
                        CDispatcher_SendError2Router(d->disp, "sSCFService_GetKeyNamesCallback(): StarRec_LL_getFirst() failed.");
                        ret = 1;
                    }
                } else {
                    do {
                        if (count++ == d->maxItems) {
                            status = scfMore;
                        } else if (GCFStruct_AppendStringListFV(fv, key->name) != 0) {
                            CDispatcher_SendError2Router(d->disp, "sSCFService_GetKeyNamesCallback(): GCFStruct_AppendStringListFV() failed.");
                            ret = 1;
                        } else {
                            rc = StarRec_LL_getNext(file->keys, &key);
                            if (rc != 0 && rc != 3) {
                                CDispatcher_SendError2Router(d->disp, "sSCFService_GetKeyNamesCallback(): StarRec_LL_getNext() failed.");
                                ret = 1;
                            }
                        }
                    } while (rc == 0 && ret == 0 && count <= d->maxItems);
                }
            }
        }
        if (ret != 0) {
            status = scfError;
        }
        if (sSCFService_SendGCFResp(d, call, "get_key_names_error", status, list) != 0) {
            CDispatcher_SendError2Router(d->disp,
                                         "sSCFService_GetKeyNamesCallback(): sSCFService_SendGCFResp() failed.");
            ret = 1;
            GCFStruct_FreeFV(fv);
        }
        if (list != NULL) {
            if (StarRec_LL_deInit(&list) != 0) {
                CDispatcher_SendError2Router(d->disp,
                                             "sSCFService_GetKeyNamesCallback(): StarRec_LL_deInit() failed.");
                ret = 1;
            }
        }
    }
    return ret;
}
