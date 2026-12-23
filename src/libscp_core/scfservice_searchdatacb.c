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
} SetSvc;

extern const char scfOk[] __asm__("d_0004a644") __attribute__((visibility("hidden")));
extern const char scfError[] __asm__("d_0004a5e8") __attribute__((visibility("hidden")));
extern const char scfInvalidValue[] __asm__("d_0004a7a8") __attribute__((visibility("hidden")));
extern const char scfInvalidFile[] __asm__("d_0004a7c4") __attribute__((visibility("hidden")));
extern const char fileNameKey[] __asm__("d_0004a79c") __attribute__((visibility("hidden")));
extern const char scfColumnNameKey[] __attribute__((visibility("hidden")));
extern const char dataKey[] __asm__("d_0004b960") __attribute__((visibility("hidden")));
extern const char lineNumberKey[] __asm__("d_0004b9e4") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_InitFV(void **fv, const char *name);
int GCFStruct_setFVValueInteger(void *fv, int value);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_GetString(SetCall *call, const char *name, char **value);
int StarRec_LL_init(void **list);
int StarRec_LL_deInit(void **list);
int StarRec_LL_addFirst(void *list, void *item);
int StarRec_LL_search(void *list, void *found, const char *key, int (*cmp)());
int StarRec_DynArray_Get(void *array, int index, void *item);
int StarRec_PAL_strcmp(const char *a, const char *b);
int sSCFService_CmpFileName() __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, void *list) __asm__("FUN_000257c8");
int sSCFService_SearchDataCallback(SetSvc *s, SetCall *call) __asm__("FUN_000274dc");

int sSCFService_SearchDataCallback(SetSvc *s, SetCall *call)
{
    const char *status = scfOk;
    int ret = 0;
    void *fv = NULL;
    void *list = NULL;
    char *name = NULL;
    char *columnName = NULL;
    char *data = NULL;
    ScfFile *file = NULL;
    void *line = NULL;
    char *cell = NULL;
    ScfColumn *column = NULL;
    int found = 0;
    SetSvc *d;
    int r;
    unsigned int i;

    if (s == NULL) {
        ret = 1;
    } else if (d = s, call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_SearchDataCallback(): invalid message.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_SearchDataCallback(): invalid message type.");
        ret = 1;
    } else if (GCFStruct_InitFV(&fv, lineNumberKey) != 0) {
        CDispatcher_SendError2Router(d->disp, "sSCFService_SearchDataCallback(): GCFStruct_InitFV() failed.");
        ret = 1;
    } else if (GCFStruct_setFVValueInteger(fv, 0) != 0) {
        CDispatcher_SendError2Router(d->disp, "sSCFService_SearchDataCallback(): GCFStruct_InitFV() failed.");
        GCFStruct_FreeFV(fv);
        ret = 1;
    } else {
        if (StarRec_LL_init(&list) != 0) {
            CDispatcher_SendError2Router(d->disp, "sSCFService_SearchDataCallback(): StarRec_LL_init() failed.");
            ret = 1;
        } else if (StarRec_LL_addFirst(list, fv) != 0) {
            CDispatcher_SendError2Router(d->disp, "sSCFService_SearchDataCallback(): StarRec_LL_addFirst() failed.");
            ret = 1;
        } else if (GCFStruct_GetString(call, fileNameKey, &name) != 0 ||
                   GCFStruct_GetString(call, scfColumnNameKey, &columnName) != 0 ||
                   GCFStruct_GetString(call, dataKey, &data) != 0) {
            status = scfInvalidValue;
        } else {
            r = StarRec_LL_search(d->files, &file, name, sSCFService_CmpFileName);
            if (r != 0) {
                if (r == 3) {
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(d->disp,
                                                 "sSCFService_SearchDataCallback(): StarRec_LL_search() failed.");
                    ret = 1;
                }
            } else {
                r = StarRec_LL_search(file->columns, &column, columnName, sSCFService_CmpFileName);
                if (r != 0) {
                    if (r == 3) {
                        status = scfInvalidValue;
                    } else {
                        CDispatcher_SendError2Router(
                            d->disp, "sSCFService_SearchDataCallback(): StarRec_LL_search() failed.");
                        ret = 1;
                    }
                } else if (StarRec_DynArray_Get(file->lines, column->index - 1, &line) != 0) {
                    CDispatcher_SendError2Router(
                        d->disp, "sSCFService_SearchDataCallback(): StarRec_DynArray_Get() failed.");
                    ret = 1;
                } else {
                    i = 0;
                    while ((ret == 0) & (i < file->lineCount) && found == 0) {
                        if (StarRec_DynArray_Get(line, i, &cell) != 0) {
                            CDispatcher_SendError2Router(
                                d->disp, "sSCFService_SearchDataCallback(): StarRec_DynArray_Get() failed.");
                            ret = 1;
                        } else if (StarRec_PAL_strcmp(cell, data) == 0) {
                            if (GCFStruct_setFVValueInteger(fv, i + 1) != 0) {
                                CDispatcher_SendError2Router(
                                    d->disp,
                                    "sSCFService_SearchDataCallback(): GCFStruct_setFVValueInteger() failed.");
                                ret = 1;
                            } else {
                                found = 1;
                            }
                        }
                        i++;
                    }
                    if ((found != 1) & (ret == 0)) {
                        if (GCFStruct_setFVValueInteger(fv, -1) != 0) {
                            CDispatcher_SendError2Router(
                                d->disp, "sSCFService_SearchDataCallback(): GCFStruct_setFVValueInteger() failed.");
                            ret = 1;
                        }
                    }
                }
            }
        }
        if (ret != 0) {
            status = scfError;
        }
        if (sSCFService_SendGCFResp(d, call, "search_data_error", status, list) != 0) {
            CDispatcher_SendError2Router(d->disp,
                                         "sSCFService_SearchDataCallback(): sSCFService_SendGCFResp() failed.");
            ret = 1;
            GCFStruct_FreeFV(fv);
        }
        if (list != NULL) {
            if (StarRec_LL_deInit(&list) != 0) {
                CDispatcher_SendError2Router(d->disp,
                                             "sSCFService_SearchDataCallback(): StarRec_LL_deInit() failed.");
                ret = 1;
            }
        }
    }
    return ret;
}
