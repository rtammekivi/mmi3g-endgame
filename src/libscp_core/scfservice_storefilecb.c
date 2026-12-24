#include "scp.h"

typedef struct ScfOut ScfOut;
typedef struct IoFile IoFile;

typedef struct GCFFV {
    struct GCFFV *next;
    int a4[3];
    int type;
    union {
        struct GCFFV *list;
        char *text;
    } value;
} GCFFV;

typedef struct SetCall {
    int messageType;
    int a4[5];
    GCFFV *values;
} SetCall;

typedef struct ScfColumn {
    const char *name;
    int index;
    int type;
} ScfColumn;

typedef struct ScfKey {
    const char *name;
    const char *info;
} ScfKey;

typedef struct ScfFile {
    const char *name;
    unsigned char separator;
    const char *a8;
    const char *a12;
    const char *a16;
    const char *language;
    const char *version;
    const char *comment;
    void *columns;
    void *keys;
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
extern const char scfColumnNames[] __asm__("d_0004a6c8") __attribute__((visibility("hidden")));
extern const char scfInvalidValue[] __asm__("d_0004a7a8") __attribute__((visibility("hidden")));
extern const char scfInvalidFile[] __asm__("d_0004a7c4") __attribute__((visibility("hidden")));
extern const char fileNameKey[] __asm__("d_0004a79c") __attribute__((visibility("hidden")));
extern const char scfAllColumns[] __asm__("d_0004ba3c") __attribute__((visibility("hidden")));
extern const char scfUtf8[] __asm__("d_0004c8cc") __attribute__((visibility("hidden")));
extern const char scfDirNameKey[] __asm__("d_0004cc80") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetString(SetCall *call, const char *name, char **value);
int GCFStruct_GetNextFV4Name(GCFFV *fv, const char *name, GCFFV **value);
int StarRec_LL_search(void *list, void *found, const char *key, int (*cmp)());
int StarRec_LL_getFirst(void *list, void *item);
int StarRec_LL_getNext(void *list, void *item);
int StarRec_LL_size(void *list, unsigned int *size);
int StarRec_DynArray_Get(void *array, int index, void *item);
int StarRec_IoFileInit(IoFile **file, const char *path, int mode, int type);
int StarRec_IoFileClose(IoFile **file);
int StarRecSCF_Open(ScfOut **scf, IoFile *file, const char *encoding);
int StarRecSCF_SetHeaderInformation(ScfOut *scf, const char *a, const char *b, const char *c, const char *language,
                                    const char *version, const char *comment);
int StarRecSCF_SetColumnDefinition(ScfOut *scf, int index, const char *name, int type);
int StarRecSCF_SetKeyInfo(ScfOut *scf, const char *name, const char *info);
int StarRecSCF_SetSeparator(ScfOut *scf, unsigned char separator);
int StarRecSCF_SetColumnDataByIndex(ScfOut *scf, int index, const char *text);
int StarRecSCF_SetColumnDataByName(ScfOut *scf, const char *name, const char *text);
int StarRecSCF_WriteDataLine(ScfOut *scf);
int StarRecSCF_Close(ScfOut *scf);
int sSCFService_CmpFileName() __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_BuildFilePath(SetSvc *s, const char *key, const char *name, char **path) __asm__("FUN_00028020");
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, void *list)
__asm__("FUN_000257c8");
int sSCFService_StoreFileCallback(SetSvc *s, SetCall *call) __asm__("FUN_0002a264");

static const char invalidMessage[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): invalid parameter 'pCallGCFStruct'.";
static const char invalidMessageType[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): invalid message type.";
static const char getFileNameFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): GCFStruct_GetString('file_name') failed.";
static const char newFileNameKey[] __attribute__((aligned(4))) = "new_file_name";
static const char getNewFileNameFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): GCFStruct_GetString('new_file_name') failed.";
static const char getColumnNamesFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): GCFStruct_GetIdentifier('column_names') failed.";
static const char invalidList[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): invalid feature value list.";
static const char notOpened[] __attribute__((aligned(4))) = "sSCFService_StoreFileCallback(): file is not opened.";
static const char searchFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): StarRec_LL_search() failed.";
static const char checkInvalidFile[] __attribute__((aligned(4))) =
    "sSCFService_CheckColumns(): invalid parameter 'pFileStruct'.";
static const char checkInvalidList[] __attribute__((aligned(4))) =
    "sSCFService_CheckColumns(): invalid parameter 'pFVColumnList'.";
static const char checkNoColumns[] __attribute__((aligned(4))) = "sSCFService_CheckColumns(): no columns available.";
static const char checkInvalidType[] __attribute__((aligned(4))) = "sSCFService_CheckColumns(): invalid data type.";
static const char checkNotAvailable[] __attribute__((aligned(4))) =
    "sSCFService_CheckColumns(): specified column not available.";
static const char checkSearchFailed[] __attribute__((aligned(4))) =
    "sSCFService_CheckColumns(): StarRec_LL_search() failed.";
static const char checkColumnsFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): sSCFService_CheckColumns() failed.";
static const char buildFilePathFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): sSCFService_BuildFilePath() failed.";
static const char ioInitFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): StarRec_IoFileInit() failed.";
static const char openFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): StarRecSCF_Open() failed.";
static const char headerInvalidScf[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoToSCF(): invalid parameter 'pSCFStruct'.";
static const char headerInvalidFile[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoToSCF(): invalid parameter 'pFileStruct'.";
static const char headerInvalidList[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoToSCF(): invalid parameter 'pFVColumnList'.";
static const char headerSetFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoToSCF(): StarRecSCF_SetHeaderInformation() failed.";
static const char headerGetFirstFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoToSCF(): StarRec_LL_getFirst() failed.";
static const char headerGetNextFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoToSCF(): StarRec_LL_getNext() failed.";
static const char headerSetColumnFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoToSCF(): StarRecSCF_SetColumnDefinition() failed.";
static const char headerInvalidType[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoToSCF(): invalid data type.";
static const char headerSearchFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoToSCF(): StarRec_LL_search() failed.";
static const char headerSetKeyFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoToSCF(): StarRecSCF_SetKeyInfo() failed.";
static const char headerSetSeparatorFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoToSCF(): StarRecSCF_SetSeparator() failed.";
static const char setHeaderFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): sSCFService_SetHeaderInfoToSCF() failed.";
static const char dataInvalidScf[] __attribute__((aligned(4))) =
    "sSCFService_SetDataToSCF(): invalid parameter 'pSCFStruct'.";
static const char dataInvalidFile[] __attribute__((aligned(4))) =
    "sSCFService_SetDataToSCF(): invalid parameter 'pFileStruct'.";
static const char dataInvalidList[] __attribute__((aligned(4))) =
    "sSCFService_SetDataToSCF(): invalid parameter 'pFVColumnList'.";
static const char dataSizeFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetDataToSCF(): StarRec_LL_size() failed.";
static const char dataGetFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetDataToSCF(): StarRec_DynArray_Get() failed.";
static const char dataSetByIndexFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetDataToSCF(): StarRecSCF_SetColumnDataByIndex() failed.";
static const char dataWriteFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetDataToSCF(): StarRecSCF_WriteDataLine() failed.";
static const char dataInvalidType[] __attribute__((aligned(4))) = "sSCFService_SetDataToSCF(): invalid data type.";
static const char dataSearchFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetDataToSCF(): StarRec_LL_search() failed.";
static const char dataSetByNameFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetDataToSCF(): StarRecSCF_SetColumnDataByName() failed.";
static const char setDataFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): sSCFService_SetDataToSCF() failed.";
static const char closeFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): StarRecSCF_Close() failed.";
static const char ioCloseFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): StarRec_IoFileClose() failed.";
static const char errorKey[] __attribute__((aligned(4))) = "store_file_error";
static const char sendRespFailed[] __attribute__((aligned(4))) =
    "sSCFService_StoreFileCallback(): sSCFService_SendGCFResp() failed.";

static __inline__ __attribute__((always_inline))
int sSCFService_CheckColumns(SetSvc *s, ScfFile *file, GCFFV *columns)
{
    int ret = 0;
    ScfColumn *column = NULL;
    GCFFV *it;
    int r;

    if (s == NULL) {
        ret = 3;
    } else if (file == NULL) {
        CDispatcher_SendError2Router(s->disp, checkInvalidFile);
        ret = 3;
    } else if (columns == NULL) {
        CDispatcher_SendError2Router(s->disp, checkInvalidList);
        ret = 3;
    } else {
        it = columns->value.list;
        if (it != NULL) {
            if (StarRec_PAL_strcmp(it->value.text, scfAllColumns) == 0) {
                if (file->columns == NULL) {
                    CDispatcher_SendError2Router(s->disp, checkNoColumns);
                    ret = 1;
                }
            } else {
                while (it != NULL && ret == 0) {
                    if (it->type != 2) {
                        CDispatcher_SendError2Router(s->disp, checkInvalidType);
                        ret = 1;
                    } else {
                        r = StarRec_LL_search(file->columns, &column, it->value.text, sSCFService_CmpFileName);
                        if (r != 0) {
                            if (r == 3) {
                                CDispatcher_SendError2Router(s->disp, checkNotAvailable);
                                ret = 1;
                            } else {
                                CDispatcher_SendError2Router(s->disp, checkSearchFailed);
                                ret = 1;
                            }
                        }
                        if (ret == 0) {
                            it = it->next;
                            column = NULL;
                        }
                    }
                }
            }
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline))
int sSCFService_SetHeaderInfoToSCF(SetSvc *s, ScfOut *scf, ScfFile *file, GCFFV *columns)
{
    int ret = 0;
    int r = 0;
    ScfKey *key = NULL;
    ScfColumn *column = NULL;
    int first = 1;
    GCFFV *it;

    if (s == NULL) {
        ret = 3;
    } else if (scf == NULL) {
        CDispatcher_SendError2Router(s->disp, headerInvalidScf);
        ret = 3;
    } else if (file == NULL) {
        CDispatcher_SendError2Router(s->disp, headerInvalidFile);
        ret = 3;
    } else if (columns == NULL) {
        CDispatcher_SendError2Router(s->disp, headerInvalidList);
        ret = 3;
    } else if (StarRecSCF_SetHeaderInformation(scf, file->a8, file->a12, file->a16, file->language, file->version,
            file->comment) != 0) {
        CDispatcher_SendError2Router(s->disp, headerSetFailed);
        ret = 1;
    } else {
        it = columns->value.list;
        if (it != NULL) {
            if (StarRec_PAL_strcmp(it->value.text, scfAllColumns) == 0) {
                while (r == 0 && ret == 0) {
                    if (first == 1) {
                        if (StarRec_LL_getFirst(file->columns, &column) != 0) {
                            CDispatcher_SendError2Router(s->disp, headerGetFirstFailed);
                            ret = 1;
                        } else {
                            first = 0;
                        }
                    } else {
                        r = StarRec_LL_getNext(file->columns, &column);
                        if (r != 0) {
                            if (r != 3) {
                                CDispatcher_SendError2Router(s->disp, headerGetNextFailed);
                                ret = 1;
                            }
                        }
                    }
                    if (ret == 0 && r == 0) {
                        if (StarRecSCF_SetColumnDefinition(scf, column->index, column->name, column->type) != 0) {
                            CDispatcher_SendError2Router(s->disp, headerSetColumnFailed);
                            ret = 1;
                        } else {
                            column = NULL;
                        }
                    }
                }
            } else {
                while (it != NULL && ret == 0) {
                    if (it->type != 2) {
                        CDispatcher_SendError2Router(s->disp, headerInvalidType);
                        ret = 1;
                    } else {
                        r = StarRec_LL_search(file->columns, &column, it->value.text, sSCFService_CmpFileName);
                        if (r != 0 && r != 3) {
                            CDispatcher_SendError2Router(s->disp, headerSearchFailed);
                            ret = 1;
                        } else if (StarRecSCF_SetColumnDefinition(scf, column->index, column->name,
                                column->type) != 0) {
                            CDispatcher_SendError2Router(s->disp, headerSetColumnFailed);
                            ret = 1;
                        } else {
                            it = it->next;
                            column = NULL;
                        }
                    }
                }
            }
        }
        if (ret == 0) {
            r = StarRec_LL_getFirst(file->keys, &key);
            if (r != 0) {
                if (r != 3) {
                    CDispatcher_SendError2Router(s->disp, headerGetFirstFailed);
                    ret = 1;
                }
            } else if (StarRecSCF_SetKeyInfo(scf, key->name, key->info) != 0) {
                CDispatcher_SendError2Router(s->disp, headerSetKeyFailed);
                ret = 1;
            } else {
                while (r == 0 && ret == 0) {
                    key = NULL;
                    r = StarRec_LL_getNext(file->keys, &key);
                    if (r != 0) {
                        if (r != 3) {
                            CDispatcher_SendError2Router(s->disp, headerGetNextFailed);
                            ret = 1;
                        }
                    } else if (StarRecSCF_SetKeyInfo(scf, key->name, key->info) != 0) {
                        CDispatcher_SendError2Router(s->disp, headerSetKeyFailed);
                        ret = 1;
                    }
                }
            }
        }
        if (ret == 0) {
            if (StarRecSCF_SetSeparator(scf, file->separator) != 0) {
                CDispatcher_SendError2Router(s->disp, headerSetSeparatorFailed);
                ret = 1;
            }
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline))
int sSCFService_SetDataToSCF(SetSvc *s, ScfOut *scf, ScfFile *file, GCFFV *columns)
{
    int ret = 0;
    void *array = NULL;
    ScfColumn *column = NULL;
    char *text = NULL;
    unsigned int count = 0;
    unsigned int i = 0;
    unsigned int j;
    GCFFV *it;

    if (s == NULL) {
        ret = 3;
    } else if (scf == NULL) {
        CDispatcher_SendError2Router(s->disp, dataInvalidScf);
        ret = 3;
    } else if (file == NULL) {
        CDispatcher_SendError2Router(s->disp, dataInvalidFile);
        ret = 3;
    } else if (columns == NULL) {
        CDispatcher_SendError2Router(s->disp, dataInvalidList);
        ret = 3;
    } else {
        it = columns->value.list;
        if (it != NULL) {
            if (StarRec_PAL_strcmp(it->value.text, scfAllColumns) == 0) {
                if (StarRec_LL_size(file->columns, &count) != 0) {
                    CDispatcher_SendError2Router(s->disp, dataSizeFailed);
                    ret = 1;
                }
                for (; i < file->lineCount && ret == 0; i++) {
                    for (j = 0; j < count && ret == 0; j++) {
                        if (StarRec_DynArray_Get(file->lines, j, &array) != 0) {
                            CDispatcher_SendError2Router(s->disp, dataGetFailed);
                            ret = 1;
                        } else if (StarRec_DynArray_Get(array, i, &text) != 0) {
                            CDispatcher_SendError2Router(s->disp, dataGetFailed);
                            ret = 1;
                        } else if (StarRecSCF_SetColumnDataByIndex(scf, j + 1, text) != 0) {
                            CDispatcher_SendError2Router(s->disp, dataSetByIndexFailed);
                            ret = 1;
                        } else {
                            text = NULL;
                            array = NULL;
                        }
                    }
                    if (ret == 0) {
                        if (StarRecSCF_WriteDataLine(scf) != 0) {
                            CDispatcher_SendError2Router(s->disp, dataWriteFailed);
                            ret = 1;
                        }
                    }
                }
            } else {
                for (i = 0; i < file->lineCount && ret == 0; i++) {
                    it = columns->value.list;
                    while (it != NULL && ret == 0) {
                        if (it->type != 2) {
                            CDispatcher_SendError2Router(s->disp, dataInvalidType);
                            ret = 1;
                        } else if (StarRec_LL_search(file->columns, &column, it->value.text,
                                sSCFService_CmpFileName) != 0) {
                            CDispatcher_SendError2Router(s->disp, dataSearchFailed);
                            ret = 1;
                        } else if (StarRec_DynArray_Get(file->lines, column->index - 1, &array) != 0) {
                            CDispatcher_SendError2Router(s->disp, dataGetFailed);
                            ret = 1;
                        } else if (StarRec_DynArray_Get(array, i, &text) != 0) {
                            CDispatcher_SendError2Router(s->disp, dataGetFailed);
                            ret = 1;
                        } else if (StarRecSCF_SetColumnDataByName(scf, column->name, text) != 0) {
                            CDispatcher_SendError2Router(s->disp, dataSetByNameFailed);
                            ret = 1;
                        } else {
                            it = it->next;
                            text = NULL;
                            column = NULL;
                            array = NULL;
                        }
                    }
                    if (ret == 0) {
                        if (StarRecSCF_WriteDataLine(scf) != 0) {
                            CDispatcher_SendError2Router(s->disp, dataWriteFailed);
                            ret = 1;
                        }
                    }
                }
            }
        }
    }
    return ret;
}

int sSCFService_StoreFileCallback(SetSvc *s, SetCall *call)
{
    int ret = 0;
    const char *status = scfOk;
    ScfFile *file = NULL;
    char *name = NULL;
    char *newName = NULL;
    char *path = NULL;
    IoFile *io = NULL;
    ScfOut *scf = NULL;
    GCFFV *columns = NULL;
    int r;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(s->disp, invalidMessage);
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, invalidMessageType);
        ret = 1;
    } else {
        if (GCFStruct_GetString(call, fileNameKey, &name) != 0) {
            CDispatcher_SendError2Router(s->disp, getFileNameFailed);
            status = scfInvalidValue;
        } else if (GCFStruct_GetString(call, newFileNameKey, &newName) != 0) {
            CDispatcher_SendError2Router(s->disp, getNewFileNameFailed);
            status = scfInvalidValue;
        } else if (GCFStruct_GetNextFV4Name(call->values, scfColumnNames, &columns) != 0) {
            CDispatcher_SendError2Router(s->disp, getColumnNamesFailed);
            status = scfInvalidValue;
        } else if (columns == NULL || columns->type != 5) {
            CDispatcher_SendError2Router(s->disp, invalidList);
            status = scfInvalidValue;
        } else {
            r = StarRec_LL_search(s->files, &file, name, sSCFService_CmpFileName);
            if (r != 0) {
                if (r == 3) {
                    CDispatcher_SendError2Router(s->disp, notOpened);
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(s->disp, searchFailed);
                    status = scfError;
                }
            } else if (sSCFService_CheckColumns(s, file, columns) != 0) {
                CDispatcher_SendError2Router(s->disp, checkColumnsFailed);
                status = scfError;
            } else if (sSCFService_BuildFilePath(s, scfDirNameKey, newName, &path) != 0) {
                CDispatcher_SendError2Router(s->disp, buildFilePathFailed);
                status = scfError;
            } else if (StarRec_IoFileInit(&io, path, 4, 2) != 0) {
                CDispatcher_SendError2Router(s->disp, ioInitFailed);
                status = scfError;
            } else if (StarRecSCF_Open(&scf, io, scfUtf8) != 0) {
                CDispatcher_SendError2Router(s->disp, openFailed);
                status = scfError;
            } else if (sSCFService_SetHeaderInfoToSCF(s, scf, file, columns) != 0) {
                CDispatcher_SendError2Router(s->disp, setHeaderFailed);
                status = scfError;
            } else if (sSCFService_SetDataToSCF(s, scf, file, columns) != 0) {
                CDispatcher_SendError2Router(s->disp, setDataFailed);
                status = scfError;
            } else if (StarRecSCF_Close(scf) != 0) {
                CDispatcher_SendError2Router(s->disp, closeFailed);
                status = scfError;
            } else if (StarRec_IoFileClose(&io) != 0) {
                CDispatcher_SendError2Router(s->disp, ioCloseFailed);
                status = scfError;
            }
        }
        if (sSCFService_SendGCFResp(s, call, errorKey, status, NULL) != 0) {
            CDispatcher_SendError2Router(s->disp, sendRespFailed);
            ret = 1;
        }
        if (path != NULL) {
            internStarRec_PAL_free(path);
            path = NULL;
        }
    }
    return ret;
}
