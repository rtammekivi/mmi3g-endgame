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

static const char invalidMessage[] __attribute__((aligned(4))) = "sSCFService_GetKeyInfoCallback(): invalid message.";
static const char invalidMessageType[] __attribute__((aligned(4))) =
    "sSCFService_GetKeyInfoCallback(): invalid message type.";
static const char keyInfoKey[] __attribute__((aligned(4))) = "key_info";
static const char initFVFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeyInfoCallback(): GCFStruct_InitFV() failed.";
const char scfSetValueFailed[] __asm__("d_0004b44c") __attribute__((visibility("hidden"), aligned(4))) =
    "sSCFService_GetKeyInfoCallback(): GCFStruct_setFVValueString() failed.";
static const char listInitFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeyInfoCallback(): StarRec_LL_init() failed.";
static const char listAddFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeyInfoCallback(): StarRec_LL_addFirst() failed.";
static const char keyNameKey[] __attribute__((aligned(4))) = "key_name";
static const char searchFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeyInfoCallback(): StarRec_LL_search() failed.";
static const char errorKey[] __attribute__((aligned(4))) = "get_key_info_error";
static const char sendRespFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeyInfoCallback(): sSCFService_SendGCFResp() failed.";
static const char listDeInitFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeyInfoCallback(): StarRec_LL_deInit() failed.";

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
        CDispatcher_SendError2Router(s->disp, invalidMessage);
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, invalidMessageType);
        ret = 1;
    } else if (GCFStruct_InitFV(&fv, keyInfoKey) != 0) {
        CDispatcher_SendError2Router(d->disp, initFVFailed);
        ret = 1;
    } else if (GCFStruct_setFVValueString(fv, emptyText) != 0) {
        CDispatcher_SendError2Router(d->disp, scfSetValueFailed);
        GCFStruct_FreeFV(fv);
        ret = 1;
    } else {
        if (StarRec_LL_init(&list) != 0) {
            CDispatcher_SendError2Router(d->disp, listInitFailed);
            ret = 1;
        } else if (StarRec_LL_addFirst(list, fv) != 0) {
            CDispatcher_SendError2Router(d->disp, listAddFailed);
            ret = 1;
        } else if (GCFStruct_GetString(call, fileNameKey, &name) != 0 ||
                   GCFStruct_GetString(call, keyNameKey, &keyName) != 0) {
            status = scfInvalidValue;
        } else {
            r = StarRec_LL_search(d->files, &file, name, sSCFService_CmpFileName);
            if (r != 0) {
                if (r == 3) {
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(d->disp, searchFailed);
                    ret = 1;
                }
            } else {
                r = StarRec_LL_search(file->keys, &key, keyName, sSCFService_CmpFileName);
                if (r != 0) {
                    if (r == 3) {
                        status = scfInvalidValue;
                    } else {
                        CDispatcher_SendError2Router(d->disp, searchFailed);
                        ret = 1;
                    }
                } else if (GCFStruct_setFVValueString(fv, key->info) != 0) {
                    CDispatcher_SendError2Router(d->disp, scfSetValueFailed);
                    ret = 1;
                }
            }
        }
        if (ret != 0) {
            status = scfError;
        }
        if (sSCFService_SendGCFResp(d, call, errorKey, status, list) != 0) {
            CDispatcher_SendError2Router(d->disp, sendRespFailed);
            ret = 1;
            GCFStruct_FreeFV(fv);
        }
        if (list != NULL) {
            if (StarRec_LL_deInit(&list) != 0) {
                CDispatcher_SendError2Router(d->disp, listDeInitFailed);
                ret = 1;
            }
        }
    }
    return ret;
}
