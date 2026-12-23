#include "scp.h"

typedef struct SetCall {
    int messageType;
} SetCall;

typedef struct ScfFile {
    int a0[8];
    void *columns;
} ScfFile;

typedef struct ScfColumn {
    int a0;
    int index;
    int flag;
} ScfColumn;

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

static const char kInvalidMessage[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDefinitionCallback(): invalid message.";
static const char kInvalidType[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDefinitionCallback(): invalid message type.";
static const char kIndex[] __attribute__((aligned(4))) = "index";
static const char kInitFV[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDefinitionCallback(): GCFStruct_InitFV() failed.";
static const char kSetInteger[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDefinitionCallback(): GCFStruct_setFVValueInteger() failed.";
static const char kFlag[] __attribute__((aligned(4))) = "flag";
static const char kListInit[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDefinitionCallback(): StarRec_LL_init() failed.";
static const char kAddFirst[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDefinitionCallback(): StarRec_LL_addFirst() failed.";
const char scfColumnNameKey[] __attribute__((aligned(4), visibility("hidden"))) = "column_name";
static const char kSearch[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDefinitionCallback(): StarRec_LL_search() failed.";
static const char kRespKey[] __attribute__((aligned(4))) = "get_column_definition_error";
static const char kSendResp[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDefinitionCallback(): sSCFService_SendGCFResp() failed.";
static const char kListDeInit[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDefinitionCallback(): StarRec_LL_deInit() failed.";

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_InitFV(void **fv, const char *name);
int GCFStruct_setFVValueInteger(void *fv, int value);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_GetString(SetCall *call, const char *name, char **value);
int StarRec_LL_init(void **list);
int StarRec_LL_deInit(void **list);
int StarRec_LL_addFirst(void *list, void *item);
int StarRec_LL_search(void *list, void *found, const char *key, int (*cmp)());
int sSCFService_CmpFileName() __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, void *list) __asm__("FUN_000257c8");
int sSCFService_GetColumnDefinitionCallback(SetSvc *s, SetCall *call) __asm__("FUN_00026330");

int sSCFService_GetColumnDefinitionCallback(SetSvc *s, SetCall *call)
{
    const char *status = scfOk;
    int ret = 0;
    void *fvIndex = NULL;
    void *fvFlag = NULL;
    void *list = NULL;
    char *name = NULL;
    char *columnName = NULL;
    ScfFile *file = NULL;
    ScfColumn *column = NULL;
    SetSvc *d;
    int r;

    if (s == NULL) {
        ret = 1;
    } else if (d = s, call == NULL) {
        CDispatcher_SendError2Router(s->disp, kInvalidMessage);
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, kInvalidType);
        ret = 1;
    } else if (GCFStruct_InitFV(&fvIndex, kIndex) != 0) {
        CDispatcher_SendError2Router(d->disp, kInitFV);
        ret = 1;
    } else if (GCFStruct_setFVValueInteger(fvIndex, 0) != 0) {
        CDispatcher_SendError2Router(d->disp, kSetInteger);
        GCFStruct_FreeFV(fvIndex);
        ret = 1;
    } else if (GCFStruct_InitFV(&fvFlag, kFlag) != 0) {
        CDispatcher_SendError2Router(d->disp, kInitFV);
        GCFStruct_FreeFV(fvIndex);
        ret = 1;
    } else if (GCFStruct_setFVValueInteger(fvFlag, 0) != 0) {
        CDispatcher_SendError2Router(d->disp, kSetInteger);
        GCFStruct_FreeFV(fvIndex);
        GCFStruct_FreeFV(fvFlag);
        ret = 1;
    } else {
        if (StarRec_LL_init(&list) != 0) {
            CDispatcher_SendError2Router(d->disp, kListInit);
            ret = 1;
        } else if (StarRec_LL_addFirst(list, fvIndex) != 0) {
            CDispatcher_SendError2Router(d->disp, kAddFirst);
            ret = 1;
        } else if (StarRec_LL_addFirst(list, fvFlag) != 0) {
            CDispatcher_SendError2Router(d->disp, kAddFirst);
            ret = 1;
        } else if (GCFStruct_GetString(call, fileNameKey, &name) != 0 ||
                   GCFStruct_GetString(call, scfColumnNameKey, &columnName) != 0) {
            status = scfInvalidValue;
        } else {
            r = StarRec_LL_search(d->files, &file, name, sSCFService_CmpFileName);
            if (r != 0) {
                if (r == 3) {
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(d->disp, kSearch);
                    ret = 1;
                }
            } else {
                r = StarRec_LL_search(file->columns, &column, columnName, sSCFService_CmpFileName);
                if (r != 0) {
                    if (r == 3) {
                        status = scfInvalidValue;
                    } else {
                        CDispatcher_SendError2Router(d->disp, kSearch);
                        ret = 1;
                    }
                } else if (GCFStruct_setFVValueInteger(fvIndex, column->index) != 0) {
                    CDispatcher_SendError2Router(d->disp, kSetInteger);
                    ret = 1;
                } else if (GCFStruct_setFVValueInteger(fvFlag, column->flag) != 0) {
                    CDispatcher_SendError2Router(d->disp, kSetInteger);
                    ret = 1;
                }
            }
        }
        if (ret != 0) {
            status = scfError;
        }
        if (sSCFService_SendGCFResp(d, call, kRespKey, status, list) != 0) {
            CDispatcher_SendError2Router(d->disp, kSendResp);
            ret = 1;
            GCFStruct_FreeFV(fvIndex);
            GCFStruct_FreeFV(fvFlag);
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
