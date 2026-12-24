#include "scp.h"

typedef struct GCFFV {
    struct GCFFV *next;
    int a4[3];
    int type;
    union {
        struct GCFFV *list;
        const char *text;
    } value;
} GCFFV;

typedef struct SetCall {
    int messageType;
    int a4[5];
    GCFFV *values;
} SetCall;

typedef struct ScfFile {
    int a0[8];
    void *columns;
    int a36;
    void *lines;
    unsigned int lineCount;
} ScfFile;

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
extern const char scfAllColumns[] __asm__("d_0004ba3c") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetString(SetCall *call, const char *name, char **value);
int GCFStruct_GetInteger(SetCall *call, const char *name, int **value);
int GCFStruct_GetNextFV4Name(GCFFV *list, const char *name, GCFFV **fv);
int GCFStruct_CountListElements(GCFFV *list, int *count);
int StarRec_LL_search(void *list, void *found, const char *key, int (*cmp)());
int StarRec_LL_size(void *list, int *size);
int StarRec_DynArray_Get(void *array, int index, void *item);
int StarRec_DynArray_Set(void *array, int index, void *item);
int StarRec_DynArray_Inc(void *array, int count);
int StarRec_DynArray_GetSize(void *array, unsigned int *size);
int sSCFService_CmpFileName() __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, void *list) __asm__("FUN_000257c8");
int sSCFService_AddDataLineCallback(SetSvc *s, SetCall *call) __asm__("FUN_00029d6c");

static __inline__ int sSCFService_AppendDataLine(SetSvc *s, ScfFile *file, const char *columnName, GCFFV *list)
{
    int ret = 0;
    void *array = NULL;
    char *cell = NULL;
    int size = 0;
    unsigned int arraySize = 0;
    int count = 0;
    GCFFV *node;
    int i;

    if (s == NULL) {
        ret = 3;
    } else if (file == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_AppendDataLine(): invalid parameter 'pFileStruct'.");
        ret = 3;
    } else if (columnName == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_AppendDataLine(): invalid parameter 'pColumnName'.");
        ret = 3;
    } else if (*columnName == '\0') {
        CDispatcher_SendError2Router(s->disp, "sSCFService_AppendDataLine(): invalid parameter '(*pColumnName)'.");
        ret = 3;
    } else if (list == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_AppendDataLine(): invalid parameter 'pFVStringList'.");
        ret = 3;
    } else {
        if (StarRec_PAL_strcmp(columnName, scfAllColumns) == 0) {
            if (StarRec_LL_size(file->columns, &size) != 0) {
                CDispatcher_SendError2Router(s->disp, "sSCFService_AppendDataLine(): StarRec_LL_size() failed.");
                ret = 1;
            } else if (GCFStruct_CountListElements(list, &count) != 0) {
                CDispatcher_SendError2Router(s->disp,
                                             "sSCFService_AppendDataLine(): GCFStruct_CountListElements() failed.");
                ret = 1;
            } else if (size != count) {
                CDispatcher_SendError2Router(
                    s->disp,
                    "sSCFService_AppendDataLine(): number of data elements does not correspond to number of columns.");
                ret = 1;
            } else {
                node = list->value.list;
                i = 0;
                while (node != NULL && ret == 0) {
                    if (node->type != 2) {
                        CDispatcher_SendError2Router(s->disp,
                                                     "sSCFService_AppendDataLine(): invalid data type.");
                        ret = 1;
                    } else if (StarRec_DynArray_Get(file->lines, i, &array) != 0) {
                        CDispatcher_SendError2Router(
                            s->disp, "sSCFService_AppendDataLine(): StarRec_DynArray_Get() failed.");
                        ret = 1;
                    } else if (StarRec_DynArray_GetSize(array, &arraySize) != 0) {
                        CDispatcher_SendError2Router(
                            s->disp, "sSCFService_AppendDataLine(): StarRec_DynArray_GetSize() failed.");
                        ret = 1;
                    } else {
                        if (arraySize == file->lineCount) {
                            if (StarRec_DynArray_Inc(array, 10) != 0) {
                                CDispatcher_SendError2Router(
                                    s->disp, "sSCFService_AppendDataLine(): StarRec_DynArray_Inc() failed.");
                                ret = 1;
                            }
                        }
                        if (ret == 0) {
                            cell = internStarRec_PAL_calloc(StarRec_PAL_strlen(node->value.text) + 1, 1);
                            if (cell == NULL) {
                                CDispatcher_SendError2Router(s->disp,
                                                             "sSCFService_AppendDataLine(): no memory available.");
                                ret = 6;
                            } else {
                                StarRec_PAL_strcpy(cell, node->value.text);
                                if (StarRec_DynArray_Set(array, file->lineCount, cell) != 0) {
                                    CDispatcher_SendError2Router(
                                        s->disp, "sSCFService_AppendDataLine(): StarRec_DynArray_Set() failed.");
                                    ret = 1;
                                } else {
                                    node = node->next;
                                    array = NULL;
                                    cell = NULL;
                                    arraySize = 0;
                                }
                            }
                        }
                    }
                    i++;
                }
            }
            if (ret == 0) {
                file->lineCount++;
            }
        } else {
            CDispatcher_SendError2Router(
                s->disp,
                "sSCFService_AppendDataLine(): functionality to append data to single column currently not implemented.");
            ret = 1;
        }
    }
    if (cell != NULL) {
        internStarRec_PAL_free(cell);
    }
    return ret;
}

int sSCFService_AddDataLineCallback(SetSvc *s, SetCall *call)
{
    int ret = 0;
    const char *status = scfOk;
    ScfFile *file = NULL;
    char *name = NULL;
    char *columnName = NULL;
    int *lineNumber = NULL;
    GCFFV *data = NULL;
    int r;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_AddDataLineCallback(): invalid parameter 'pCallGCFStruct'.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_AddDataLineCallback(): invalid message type.");
        ret = 1;
    } else {
        if (GCFStruct_GetString(call, fileNameKey, &name) != 0) {
            CDispatcher_SendError2Router(
                s->disp, "sSCFService_AddDataLineCallback(): GCFStruct_GetIdentifier('file_name') failed.");
            status = scfInvalidValue;
        } else if (GCFStruct_GetInteger(call, lineNumberKey, &lineNumber) != 0) {
            CDispatcher_SendError2Router(
                s->disp, "sSCFService_AddDataLineCallback(): GCFStruct_GetIdentifier('line_number') failed.");
            status = scfInvalidValue;
        } else if (GCFStruct_GetString(call, scfColumnNameKey, &columnName) != 0) {
            CDispatcher_SendError2Router(
                s->disp, "sSCFService_AddDataLineCallback(): GCFStruct_GetIdentifier('column_name') failed.");
            status = scfInvalidValue;
        } else if (GCFStruct_GetNextFV4Name(call->values, dataKey, &data) != 0) {
            CDispatcher_SendError2Router(
                s->disp, "sSCFService_AddDataLineCallback(): GCFStruct_GetIdentifier('data') failed.");
            status = scfInvalidValue;
        } else if (data == NULL || data->type != 5) {
            CDispatcher_SendError2Router(s->disp,
                                         "sSCFService_AddDataLineCallback(): invalid feature value list.");
            status = scfInvalidValue;
        } else {
            r = StarRec_LL_search(s->files, &file, name, sSCFService_CmpFileName);
            if (r != 0) {
                if (r == 3) {
                    CDispatcher_SendError2Router(s->disp,
                                                 "sSCFService_AddDataLineCallback(): file is not opened.");
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(s->disp,
                                                 "sSCFService_AddDataLineCallback(): StarRec_LL_search() failed.");
                    status = scfError;
                }
            } else if (*lineNumber == -1) {
                if (sSCFService_AppendDataLine(s, file, columnName, data) != 0) {
                    CDispatcher_SendError2Router(
                        s->disp, "sSCFService_AddDataLineCallback(): sSCFService_AppendDataLine() failed.");
                    status = scfError;
                }
            } else {
                CDispatcher_SendError2Router(s->disp,
                                             "sSCFService_AddDataLineCallback(): functionality to add data to a "
                                             "specified line number currently not implemented.");
                status = scfError;
            }
        }
        if (sSCFService_SendGCFResp(s, call, "add_data_line_error", status, NULL) != 0) {
            CDispatcher_SendError2Router(s->disp,
                                         "sSCFService_AddDataLineCallback(): sSCFService_SendGCFResp() failed.");
            ret = 1;
        }
    }
    return ret;
}
