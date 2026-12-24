#include "scp.h"

typedef struct TefFile TefFile;

typedef struct SetCall {
    int messageType;
} SetCall;

typedef struct ScfColumn {
    const char *name;
    int index;
} ScfColumn;

typedef struct ScfFile {
    const char *name;
    unsigned char encoding;
    int a8[3];
    const char *language;
    const char *version;
    const char *comment;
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

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetString(SetCall *call, const char *name, char **value);
int StarRec_LL_search(void *list, void *found, const char *key, int (*cmp)());
int StarRec_DynArray_Get(void *array, int index, void *item);
int StarRec_IoFileInit(void **file, const char *path, int mode, int type);
int StarRec_IoFileClose(void **file);
int StarRecTEF_Open(TefFile **tef, void *file, const char *encoding);
int StarRecTEF_SetHeaderInformation(TefFile *tef, const char *language, const char *version, const char *comment,
                                    int format, int encoding);
int StarRecTEF_SetTEFData(TefFile *tef, int id, const char *ortho, int count, char **pho);
int StarRecTEF_SetTEFData2(TefFile *tef, int id, const char *ortho, const char *pho);
int StarRecTEF_Close(TefFile *tef);
int StarRec_PAL_sscanf(const char *text, const char *format, ...);
int sSCFService_CmpFileName() __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_BuildFilePath(SetSvc *s, const char *key, const char *name, char **path) __asm__("FUN_00028020");
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, void *list)
__asm__("FUN_000257c8");
int sSCFService_CreateTEFFileCallback(SetSvc *s, SetCall *call) __asm__("FUN_000282b8");

static const char invalidMessage[] __attribute__((aligned(4))) =
    "sSCFService_CreateTEFFileCallback(): invalid message.";
static const char invalidMessageType[] __attribute__((aligned(4))) =
    "sSCFService_CreateTEFFileCallback(): invalid message type.";
static const char tefFileNameKey[] __attribute__((aligned(4))) = "tef_file_name";
static const char idColumnKey[] __attribute__((aligned(4))) = "id_column";
static const char orthoColumnKey[] __attribute__((aligned(4))) = "ortho_column";
static const char phoColumnKey[] __attribute__((aligned(4))) = "pho_column";
static const char searchFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreateTEFFileCallback(): StarRec_LL_search() failed.";
static const char checkInvalidParameter[] __attribute__((aligned(4))) =
    "sSCFService_CheckTEFColumns(): invalid parameter.";
static const char checkSearchFailed[] __attribute__((aligned(4))) =
    "sSCFService_CheckTEFColumns(): StarRec_LL_search() failed.";
static const char checkColumnsFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreateTEFFileCallback(): sSCFService_CheckTEFColumns() failed.";
const char tefDirNameKey[] __asm__("d_0004c874") __attribute__((visibility("hidden"), aligned(4))) = "tef_dirname";
static const char buildFilePathFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreateTEFFileCallback(): sSCFService_BuildFilePath() failed.";
const char scfUtf8[] __asm__("d_0004c8cc") __attribute__((visibility("hidden"), aligned(4))) = "UTF-8";
static const char setHeaderFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreateTEFFileCallback(): StarRec_PAL_sprintf() failed.";
static const char writeInvalidParameter[] __attribute__((aligned(4))) =
    "sSCFService_WriteTEFBody(): invalid parameter.";
static const char writeGetFailed[] __attribute__((aligned(4))) =
    "sSCFService_WriteTEFBody(): StarRec_DynArray_Get() failed.";
static const char idFormat[] __attribute__((aligned(4))) = "%d";
static const char writeScanFailed[] __attribute__((aligned(4))) =
    "sSCFService_WriteTEFBody(): StarRec_PAL_sscanf() failed.";
static const char writeNoInteger[] __attribute__((aligned(4))) = "sSCFService_WriteTEFBody(): no integer in ID column.";
static const char writeSetDataFailed[] __attribute__((aligned(4))) =
    "sSCFService_WriteTEFBody(): StarRecTEF_SetTEFData() failed.";
static const char writeSetData2Failed[] __attribute__((aligned(4))) =
    "sSCFService_WriteTEFBody(): StarRecTEF_SetTEFData2() failed.";
static const char writeInvalidCount[] __attribute__((aligned(4))) =
    "sSCFService_WriteTEFBody(): Invalid phonetic count.";
static const char writeBodyFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreateTEFFileCallback(): sSCFService_WriteTEFBody() failed.";
static const char tefCloseFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreateTEFFileCallback(): StarRecTEF_Close() failed.";
static const char ioCloseFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreateTEFFileCallback(): StarRec_IoFileClose() failed.";
static const char createTefFileError[] __attribute__((aligned(4))) = "create_tef_file_error";
static const char sendRespFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreateTEFFileCallback(): sSCFService_SendGCFResp() failed.";

static __inline__ __attribute__((always_inline)) int
sSCFService_CheckTEFColumns(SetSvc *svc, ScfFile *file, const char *idName, const char *orthoName, const char *phoName,
                            int *idColumn, int *orthoColumn, int *phoColumn)
{
    int ret = 0;
    SetSvc *s;
    ScfColumn *idElem = NULL;
    ScfColumn *orthoElem = NULL;
    ScfColumn *phoElem = NULL;
    int r;

    if (svc == NULL) {
        ret = 2;
    } else if (s = svc, file == NULL || idName == NULL || orthoName == NULL || phoName == NULL ||
               idColumn == NULL || orthoColumn == NULL || phoColumn == NULL) {
        CDispatcher_SendError2Router(s->disp, checkInvalidParameter);
        ret = 3;
    } else {
        r = StarRec_LL_search(file->columns, &orthoElem, orthoName, sSCFService_CmpFileName);
        if (r != 0) {
            if (r == 3) {
                ret = 4;
            } else {
                CDispatcher_SendError2Router(s->disp, checkSearchFailed);
                ret = 1;
            }
        } else {
            *orthoColumn = orthoElem->index;
        }
        if (ret == 0) {
            if (*phoName == '\0') {
                *phoColumn = 0;
            } else {
                r = StarRec_LL_search(file->columns, &phoElem, phoName, sSCFService_CmpFileName);
                if (r != 0) {
                    if (r == 3) {
                        ret = 4;
                    } else {
                        CDispatcher_SendError2Router(s->disp, checkSearchFailed);
                        ret = 1;
                    }
                } else {
                    *phoColumn = phoElem->index;
                }
            }
        }
        if (ret == 0) {
            if (*idName == '\0') {
                *idColumn = 0;
            } else {
                r = StarRec_LL_search(file->columns, &idElem, idName, sSCFService_CmpFileName);
                if (r != 0) {
                    if (r == 3) {
                        ret = 4;
                    } else {
                        CDispatcher_SendError2Router(s->disp, checkSearchFailed);
                        ret = 1;
                    }
                } else {
                    *idColumn = idElem->index;
                }
            }
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int
sSCFService_WriteTEFBody(SetSvc *svc, ScfFile *file, TefFile *tef, int idColumn,
                         int orthoColumn, int phoColumn)
{
    int ret = 0;
    SetSvc *s;
    int id = 0;
    void *idArray = NULL;
    char *idText = NULL;
    char *orthoText = NULL;
    void *orthoArray = NULL;
    void *phoArray = NULL;
    char *phoText = NULL;
    unsigned int empty;
    int count = 0;
    unsigned int i;
    int r;

    if (svc == NULL) {
        ret = 2;
    } else if (s = svc, file == NULL || tef == NULL) {
        CDispatcher_SendError2Router(s->disp, writeInvalidParameter);
        ret = 3;
    } else {
        if (StarRec_DynArray_Get(file->lines, orthoColumn - 1, &orthoArray) != 0) {
            CDispatcher_SendError2Router(s->disp, writeGetFailed);
            ret = 1;
        } else if (phoColumn != 0) {
            if (StarRec_DynArray_Get(file->lines, phoColumn - 1, &phoArray) != 0) {
                CDispatcher_SendError2Router(s->disp, writeGetFailed);
                ret = 1;
            }
        }
        if (ret == 0) {
            if (idColumn != 0) {
                if (StarRec_DynArray_Get(file->lines, idColumn - 1, &idArray) != 0) {
                    CDispatcher_SendError2Router(s->disp, writeGetFailed);
                    ret = 1;
                }
            }
        }
        if (ret == 0) {
            for (i = 0; i < file->lineCount && ret == 0; i++) {
                empty = 0;
                if (idColumn == 0) {
                    id = i + 1;
                } else if (StarRec_DynArray_Get(idArray, i, &idText) != 0) {
                    CDispatcher_SendError2Router(s->disp, writeGetFailed);
                    ret = 1;
                } else if (*idText != '\0') {
                    r = StarRec_PAL_sscanf(idText, idFormat, &id);
                    if (r == -1) {
                        CDispatcher_SendError2Router(s->disp, writeScanFailed);
                        ret = 1;
                    } else if (r == 0) {
                        CDispatcher_SendError2Router(s->disp, writeNoInteger);
                        ret = 1;
                    }
                } else {
                    empty = 1;
                }
                if (ret == 0 && empty == 0) {
                    if (phoColumn == 0) {
                        phoText = NULL;
                        count = 0;
                    } else if (StarRec_DynArray_Get(phoArray, i, &phoText) != 0) {
                        CDispatcher_SendError2Router(s->disp, writeGetFailed);
                        ret = 1;
                    } else if (*phoText == '\0') {
                        count = 0;
                    } else {
                        count = 1;
                    }
                }
                if (ret == 0 && empty == 0) {
                    if (StarRec_DynArray_Get(orthoArray, i, &orthoText) != 0) {
                        CDispatcher_SendError2Router(s->disp, writeGetFailed);
                        ret = 1;
                    } else if (*orthoText != '\0' || count != 0) {
                        if (count == 0) {
                            if (StarRecTEF_SetTEFData(tef, id, orthoText, 0, &phoText) != 0) {
                                CDispatcher_SendError2Router(s->disp, writeSetDataFailed);
                                ret = 1;
                            }
                        } else if (count == 1) {
                            if (StarRecTEF_SetTEFData2(tef, id, orthoText, phoText) != 0) {
                                CDispatcher_SendError2Router(s->disp, writeSetData2Failed);
                                ret = 1;
                            }
                        } else {
                            CDispatcher_SendError2Router(s->disp, writeInvalidCount);
                            ret = 1;
                        }
                    }
                }
            }
        }
    }
    return ret;
}

int sSCFService_CreateTEFFileCallback(SetSvc *svc, SetCall *call)
{
    SetSvc *s;
    int ret = 0;
    const char *status = scfOk;
    char *fileName = NULL;
    char *tefFileName = NULL;
    char *idName = NULL;
    char *orthoName = NULL;
    char *phoName = NULL;
    ScfFile *file = NULL;
    TefFile *tef = NULL;
    char *path = NULL;
    void *io = NULL;
    int idColumn = 0;
    int orthoColumn = 0;
    int phoColumn = 0;
    int r;

    if (svc == NULL) {
        ret = 1;
    } else if (s = svc, call == NULL) {
        CDispatcher_SendError2Router(s->disp, invalidMessage);
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, invalidMessageType);
        ret = 1;
    } else {
        if (GCFStruct_GetString(call, fileNameKey, &fileName) != 0) {
            status = scfInvalidValue;
        } else if (GCFStruct_GetString(call, tefFileNameKey, &tefFileName) != 0) {
            status = scfInvalidValue;
        } else if (GCFStruct_GetString(call, idColumnKey, &idName) != 0) {
            status = scfInvalidValue;
        } else if (GCFStruct_GetString(call, orthoColumnKey, &orthoName) != 0) {
            status = scfInvalidValue;
        } else if (GCFStruct_GetString(call, phoColumnKey, &phoName) != 0) {
            status = scfInvalidValue;

        } else {
            r = StarRec_LL_search(s->files, &file, fileName, sSCFService_CmpFileName);
            if (r != 0) {
                if (r == 3) {
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(s->disp, searchFailed);
                    ret = 1;
                }
            } else {
                r = sSCFService_CheckTEFColumns(s, file, idName, orthoName, phoName, &idColumn, &orthoColumn,
                                                &phoColumn);
                if (r != 0) {
                    if (r == 4) {
                        status = scfInvalidValue;
                    } else {
                        CDispatcher_SendError2Router(s->disp, checkColumnsFailed);
                        ret = 1;
                    }
                } else if (sSCFService_BuildFilePath(s, tefDirNameKey, tefFileName, &path) != 0) {
                    CDispatcher_SendError2Router(s->disp, buildFilePathFailed);
                    ret = 1;
                } else if (StarRec_IoFileInit(&io, path, 4, 2) != 0) {
                    status = scfInvalidFile;
                } else if (StarRecTEF_Open(&tef, io, scfUtf8) != 0) {
                    status = scfInvalidFile;
                } else if (StarRecTEF_SetHeaderInformation(tef, file->language, file->version, file->comment, 10,
                                                           file->encoding) != 0) {
                    CDispatcher_SendError2Router(s->disp, setHeaderFailed);
                    ret = 1;
                } else if (sSCFService_WriteTEFBody(s, file, tef, idColumn, orthoColumn, phoColumn) != 0) {
                    CDispatcher_SendError2Router(s->disp, writeBodyFailed);
                    ret = 1;
                } else if (StarRecTEF_Close(tef) != 0) {
                    CDispatcher_SendError2Router(s->disp, tefCloseFailed);
                    ret = 1;
                } else if (StarRec_IoFileClose(&io) != 0) {
                    CDispatcher_SendError2Router(s->disp, ioCloseFailed);
                    ret = 1;
                }
            }
        }
        if (ret != 0) {
            status = scfError;
        }
        if (sSCFService_SendGCFResp(s, call, createTefFileError, status, NULL) != 0) {
            CDispatcher_SendError2Router(s->disp, sendRespFailed);
            ret = 1;
        }
        if (StarRec_PAL_strcmp(scfOk, status) != 0 || ret != 0) {
            if (tef != NULL) {
                StarRecTEF_Close(tef);
            }
            if (io != NULL) {
                StarRec_IoFileClose(&io);
            }
        }
        if (path != NULL) {
            internStarRec_PAL_free(path);
        }
    }
    return ret;
}
