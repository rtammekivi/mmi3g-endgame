#include "scp.h"

typedef struct SetCall {
    int messageType;
} SetCall;

typedef struct ScfFile {
    int a0[8];
    void *columns;
} ScfFile;

typedef struct ScfColumn {
    char *name;
} ScfColumn;

typedef struct SetSvc {
    void *disp;
    int a4;
    void *files;
    unsigned int maxItems;
} SetSvc;


extern const char scfError[] __asm__("d_0004a5e8") __attribute__((visibility("hidden")));

const char scfOk[] __asm__("d_0004a644") __attribute__((aligned(4), visibility("hidden"))) = "SCF_SERVICE_OK";
static const char kInvalidMessage[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnNamesCallback(): invalid message.";
static const char kInvalidType[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnNamesCallback(): invalid message type.";
const char scfColumnNames[] __asm__("d_0004a6c8") __attribute__((aligned(4), visibility("hidden"))) = "column_names";
const char scfGetDataInitListFV[] __asm__("d_0004a6d8") __attribute__((aligned(4), visibility("hidden"))) =
    "sSCFService_GetDataCallback(): GCFStruct_InitListFV() failed.";
static const char kListInit[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnNamesCallback(): StarRec_LL_init() failed.";
static const char kAddFirst[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnNamesCallback(): StarRec_LL_addFirst() failed.";
const char fileNameKey[] __asm__("d_0004a79c") __attribute__((aligned(4), visibility("hidden"))) = "file_name";
const char scfInvalidValue[] __asm__("d_0004a7a8") __attribute__((aligned(4), visibility("hidden"))) =
    "SCF_SERVICE_INVALID_VALUE";
const char scfInvalidFile[] __asm__("d_0004a7c4") __attribute__((aligned(4), visibility("hidden"))) =
    "SCF_SERVICE_INVALID_FILE";
static const char kSearch[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnNamesCallback(): StarRec_LL_search() failed.";
static const char kGetFirst[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnNamesCallback(): StarRec_LL_getFirst() failed.";
const char scfMore[] __asm__("d_0004a868") __attribute__((aligned(4), visibility("hidden"))) = "SCF_SERVICE_MORE";
static const char kAppend[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnNamesCallback(): GCFStruct_AppendStringListFV() failed.";
static const char kGetNext[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnNamesCallback(): StarRec_LL_getNext() failed.";
static const char kRespKey[] __attribute__((aligned(4))) = "get_column_names_error";
static const char kSendResp[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnNamesCallback(): sSCFService_SendGCFResp() failed.";
static const char kListDeInit[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnNamesCallback(): StarRec_LL_deInit() failed.";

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
int sSCFService_GetColumnNamesCallback(SetSvc *s, SetCall *call) __asm__("FUN_00025a0c");

int sSCFService_GetColumnNamesCallback(SetSvc *s, SetCall *call)
{
    const char *status = scfOk;
    int ret = 0;
    void *fv = NULL;
    void *list = NULL;
    char *name = NULL;
    ScfFile *file = NULL;
    ScfColumn *column = NULL;
    unsigned int count = 0;
    SetSvc *d;
    int rc;

    if (s == NULL) {
        ret = 1;
    } else if (d = s, call == NULL) {
        CDispatcher_SendError2Router(s->disp, kInvalidMessage);
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, kInvalidType);
        ret = 1;
    } else if (GCFStruct_InitListFV(&fv, scfColumnNames) != 0) {
        CDispatcher_SendError2Router(d->disp, scfGetDataInitListFV);
        ret = 1;
    } else {
        if (StarRec_LL_init(&list) != 0) {
            CDispatcher_SendError2Router(d->disp, kListInit);
            ret = 1;
        } else if (StarRec_LL_addFirst(list, fv) != 0) {
            CDispatcher_SendError2Router(d->disp, kAddFirst);
            ret = 1;
        } else if (GCFStruct_GetString(call, fileNameKey, &name) != 0) {
            status = scfInvalidValue;
        } else {
            rc = StarRec_LL_search(d->files, &file, name, sSCFService_CmpFileName);
            if (rc != 0) {
                if (rc == 3) {
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(d->disp, kSearch);
                    ret = 1;
                }
            } else {
                rc = StarRec_LL_getFirst(file->columns, &column);
                if (rc != 0) {
                    if (rc != 3) {
                        CDispatcher_SendError2Router(d->disp, kGetFirst);
                        ret = 1;
                    }
                } else {
                    do {
                        if (count++ == d->maxItems) {
                            status = scfMore;
                        } else if (GCFStruct_AppendStringListFV(fv, column->name) != 0) {
                            CDispatcher_SendError2Router(d->disp, kAppend);
                            ret = 1;
                        } else {
                            rc = StarRec_LL_getNext(file->columns, &column);
                            if (rc != 0 && rc != 3) {
                                CDispatcher_SendError2Router(d->disp, kGetNext);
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
        if (sSCFService_SendGCFResp(d, call, kRespKey, status, list) != 0) {
            CDispatcher_SendError2Router(d->disp, kSendResp);
            ret = 1;
            GCFStruct_FreeFV(fv);
        }
        if (list != NULL) {
            if (StarRec_LL_deInit(&list) != 0) {
                CDispatcher_SendError2Router(d->disp, kListDeInit);
                ret = 1;
            }
        }
    }
    return ret;
}
