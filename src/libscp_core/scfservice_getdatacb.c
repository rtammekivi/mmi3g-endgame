#include "scp.h"

typedef struct SetCall {
    int messageType;
} SetCall;

typedef struct ScfFile {
    int a0[8];
    void *columns;
    int a36;
    void *lines;
    unsigned int lineCount;
} ScfFile;

typedef struct ScfColumn {
    int a0;
    int index;
} ScfColumn;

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
extern const char scfMore[] __asm__("d_0004a868") __attribute__((visibility("hidden")));
extern const char scfGetDataInitListFV[] __asm__("d_0004a6d8") __attribute__((visibility("hidden")));
extern const char fileNameKey[] __asm__("d_0004a79c") __attribute__((visibility("hidden")));
extern const char scfColumnNameKey[] __attribute__((visibility("hidden")));

static const char invalidMessage[] __attribute__((aligned(4))) = "sSCFService_GetDataCallback(): invalid message.";
static const char invalidMessageType[] __attribute__((aligned(4))) =
    "sSCFService_GetDataCallback(): invalid message type.";
const char dataKey[] __asm__("d_0004b960") __attribute__((aligned(4), visibility("hidden"))) = "data";
const char scfListInitFailed[] __asm__("d_0004b968") __attribute__((aligned(4), visibility("hidden"))) =
    "sSCFService_GetDataCallback(): StarRec_LL_init() failed.";
const char scfListAddFailed[] __asm__("d_0004b9a4") __attribute__((aligned(4), visibility("hidden"))) =
    "sSCFService_GetDataCallback(): StarRec_LL_addFirst() failed.";
const char lineNumberKey[] __asm__("d_0004b9e4") __attribute__((aligned(4), visibility("hidden"))) = "line_number";
const char lineCountKey[] __asm__("d_0004b9f0") __attribute__((aligned(4), visibility("hidden"))) = "line_count";
const char scfUnloadFileSearch[] __asm__("d_0004b9fc") __attribute__((aligned(4), visibility("hidden"))) =
    "sSCFService_UnloadFileCallback(): StarRec_LL_search() failed.";
const char scfAllColumns[] __asm__("d_0004ba3c") __attribute__((aligned(4), visibility("hidden"))) = "*";
static const char sizeFailed[] __attribute__((aligned(4))) = "sSCFService_GetDataCallback(): StarRec_LL_size() failed.";
static const char arrayGetFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetDataCallback(): StarRec_DynArray_Get() failed.";
static const char appendFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetDataCallback(): GCFStruct_AppendStringListFV() failed.";
static const char searchFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetDataCallback(): StarRec_LL_search() failed.";
static const char errorKey[] __attribute__((aligned(4))) = "get_data_error";
const char scfSendRespFailed[] __asm__("d_0004bb50") __attribute__((aligned(4), visibility("hidden"))) =
    "sSCFService_GetDataCallback(): sSCFService_SendGCFResp() failed.";
const char scfListDeInitFailed[] __asm__("d_0004bb94") __attribute__((aligned(4), visibility("hidden"))) =
    "sSCFService_GetDataCallback(): StarRec_LL_deInit() failed.";

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_AppendStringListFV(void *fv, const char *value);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_GetString(SetCall *call, const char *name, char **value);
int GCFStruct_GetInteger(SetCall *call, const char *name, int **value);
int StarRec_LL_init(void **list);
int StarRec_LL_deInit(void **list);
int StarRec_LL_addFirst(void *list, void *item);
int StarRec_LL_search(void *list, void *found, const char *key, int (*cmp)());
int StarRec_LL_size(void *list, unsigned int *size);
int StarRec_DynArray_Get(void *array, int index, void *item);
int StarRec_PAL_strcmp(const char *a, const char *b);
int sSCFService_CmpFileName() __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, void *list)
    __asm__("FUN_000257c8");
int sSCFService_GetDataCallback(SetSvc *s, SetCall *call) __asm__("FUN_00026fc0");

int sSCFService_GetDataCallback(SetSvc *s, SetCall *call)
{
    const char *status = scfOk;
    int ret = 0;
    char *name = NULL;
    char *columnName = NULL;
    int *lineNumber = NULL;
    int *lineCount = NULL;
    ScfFile *file = NULL;
    unsigned int size = 0;
    void *line = NULL;
    char *cell = NULL;
    void *list = NULL;
    void *fv = NULL;
    ScfColumn *column = NULL;
    SetSvc *d;
    int r;
    unsigned int last;
    unsigned int i;
    unsigned int count;

    if (s == NULL) {
        ret = 1;
    } else if (d = s, call == NULL) {
        CDispatcher_SendError2Router(s->disp, invalidMessage);
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, invalidMessageType);
        ret = 1;
    } else if (GCFStruct_InitListFV(&fv, dataKey) != 0) {
        CDispatcher_SendError2Router(d->disp, scfGetDataInitListFV);
        ret = 1;
    } else {
        if (StarRec_LL_init(&list) != 0) {
            CDispatcher_SendError2Router(d->disp, scfListInitFailed);
            ret = 1;
        } else if (StarRec_LL_addFirst(list, fv) != 0) {
            CDispatcher_SendError2Router(d->disp, scfListAddFailed);
            ret = 1;
        } else if (GCFStruct_GetString(call, fileNameKey, &name) != 0) {
            status = scfInvalidValue;
        } else if (GCFStruct_GetInteger(call, lineNumberKey, &lineNumber) != 0) {
            status = scfInvalidValue;
        } else if (GCFStruct_GetInteger(call, lineCountKey, &lineCount) != 0) {
            status = scfInvalidValue;
        } else if (GCFStruct_GetString(call, scfColumnNameKey, &columnName) != 0) {
            status = scfInvalidValue;
        } else {
            r = StarRec_LL_search(d->files, &file, name, sSCFService_CmpFileName);
            if (r != 0) {
                if (r == 3) {
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(d->disp, scfUnloadFileSearch);
                    ret = 1;
                }
            } else if (*lineNumber <= 0 || *lineNumber > file->lineCount) {
                status = scfInvalidValue;
            } else {
                if (*lineCount < 0) {
                    last = file->lineCount;
                } else {
                    last = *lineNumber + *lineCount - 1;
                    if (last > file->lineCount) {
                        last = file->lineCount;
                    }
                }
                if (StarRec_PAL_strcmp(columnName, scfAllColumns) == 0) {
                    if (*lineCount == 1) {
                        if (StarRec_LL_size(file->columns, &size) != 0) {
                            CDispatcher_SendError2Router(d->disp, sizeFailed);
                            ret = 1;
                        } else {
                            for (i = 0, count = 0; (ret == 0) & (i < size) && count <= d->maxItems; i++, count++) {
                                if (count == d->maxItems) {
                                    status = scfMore;
                                } else if (StarRec_DynArray_Get(file->lines, i, &line) != 0) {
                                    CDispatcher_SendError2Router(d->disp, arrayGetFailed);
                                    ret = 1;
                                } else if (StarRec_DynArray_Get(line, *lineNumber - 1, &cell) != 0) {
                                    CDispatcher_SendError2Router(d->disp, arrayGetFailed);
                                    ret = 1;
                                } else if (GCFStruct_AppendStringListFV(fv, cell) != 0) {
                                    CDispatcher_SendError2Router(d->disp, appendFailed);
                                    ret = 1;
                                }
                            }
                        }
                    } else {
                        status = scfInvalidValue;
                    }
                } else {
                    r = StarRec_LL_search(file->columns, &column, columnName, sSCFService_CmpFileName);
                    if (r != 0) {
                        if (r == 3) {
                            status = scfInvalidValue;
                        } else {
                            CDispatcher_SendError2Router(d->disp, searchFailed);
                            ret = 1;
                        }
                    } else if (StarRec_DynArray_Get(file->lines, column->index - 1, &line) != 0) {
                        CDispatcher_SendError2Router(d->disp, arrayGetFailed);
                        ret = 1;
                    } else {
                        for (i = *lineNumber, count = 0; (ret == 0) & (i <= last) && count <= d->maxItems; i++,
                            count++) {
                            if (count == d->maxItems) {
                                status = scfMore;
                            } else if (StarRec_DynArray_Get(line, i - 1, &cell) != 0) {
                                CDispatcher_SendError2Router(d->disp, arrayGetFailed);
                                ret = 1;
                            } else if (GCFStruct_AppendStringListFV(fv, cell) != 0) {
                                CDispatcher_SendError2Router(d->disp, appendFailed);
                                ret = 1;
                            }
                        }
                    }
                }
            }
        }
        if (ret != 0) {
            status = scfError;
        }
        if (sSCFService_SendGCFResp(d, call, errorKey, status, list) != 0) {
            CDispatcher_SendError2Router(d->disp, scfSendRespFailed);
            ret = 1;
            GCFStruct_FreeFV(fv);
        }
        if (list != NULL) {
            if (StarRec_LL_deInit(&list) != 0) {
                CDispatcher_SendError2Router(d->disp, scfListDeInitFailed);
                ret = 1;
            }
        }
    }
    return ret;
}
