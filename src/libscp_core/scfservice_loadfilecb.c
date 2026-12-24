#include "scp.h"

typedef struct Scf Scf;
typedef struct IoFile IoFile;
typedef struct DynArray DynArray;
typedef struct LinkedList LinkedList;

typedef enum ScfState {
    SCF_NEXT_LINE = 0,
    SCF_END = 1,
    SCF_FORMAT_ERROR = 6
} ScfState;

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
    char *name;
    int index;
    int type;
} ScfColumn;

typedef struct ScfKey {
    char *name;
    char *info;
} ScfKey;

typedef struct ScfHeader {
    char *identifier;
    int major;
    int minor;
    char *language;
    char *version;
    char *comment;
} ScfHeader;

typedef struct ScfFile {
    char *name;
    unsigned char separator;
    ScfHeader header;
    LinkedList *columns;
    LinkedList *keys;
    DynArray *lines;
    unsigned int lineCount;
} ScfFile;

typedef struct SetSvc {
    void *disp;
    int a4;
    LinkedList *files;
} SetSvc;

extern const char scfOk[] __asm__("d_0004a644") __attribute__((visibility("hidden")));
extern const char scfError[] __asm__("d_0004a5e8") __attribute__((visibility("hidden")));
extern const char scfColumnNames[] __asm__("d_0004a6c8") __attribute__((visibility("hidden")));
extern const char scfInvalidValue[] __asm__("d_0004a7a8") __attribute__((visibility("hidden")));
extern const char scfInvalidFile[] __asm__("d_0004a7c4") __attribute__((visibility("hidden")));
extern const char fileNameKey[] __asm__("d_0004a79c") __attribute__((visibility("hidden")));
extern const char emptyText[] __asm__("d_0004aabc") __attribute__((visibility("hidden")));
extern const char scfAllColumns[] __asm__("d_0004ba3c") __attribute__((visibility("hidden")));
extern const char scfUtf8[] __asm__("d_0004c8cc") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetString(SetCall *call, const char *name, char **value);
int GCFStruct_GetNextFV4Name(GCFFV *fv, const char *name, GCFFV **value);
int StarRec_LL_init(LinkedList **list);
int StarRec_LL_search(LinkedList *list, void *found, const char *key, int (*cmp)());
int StarRec_LL_seek(LinkedList *list, void *item);
int StarRec_LL_remove(LinkedList *list, void *item);
int StarRec_LL_addLast(LinkedList *list, void *item);
int StarRec_LL_getFirst(LinkedList *list, void *item);
int StarRec_LL_getNext(LinkedList *list, void *item);
int StarRec_LL_size(LinkedList *list, unsigned int *size);
int StarRec_DynArray_Init(DynArray **array, unsigned int size);
int StarRec_DynArray_Get(DynArray *array, int index, void *item);
int StarRec_DynArray_Set(DynArray *array, int index, void *item);
int StarRec_DynArray_Inc(DynArray *array, unsigned int count);
int StarRec_IoFileInit(IoFile **file, const char *path, int mode, int type);
int StarRec_IoFileClose(IoFile **file);
int StarRec_IoSeek(IoFile *file, int offset, int origin);
int StarRec_IoTell(IoFile *file, int *offset);
int StarRecSCF_Open(Scf **scf, IoFile *file, const char *encoding);
int StarRecSCF_Close(Scf *scf);
int StarRecSCF_GetHeaderInformation(Scf *scf, char **identifier, int *major, int *minor, char **language,
                                    char **version, char **comment);
int StarRecSCF_RegisterKey(Scf *scf, const char *name);
ScfState StarRecSCF_CheckNextLine(Scf *scf);
int StarRecSCF_GetAllKeys(Scf *scf, char ***keys, unsigned int *count);
int StarRecSCF_GetKeyInfo(Scf *scf, const char *name, char **info, int *size);
int StarRecSCF_GetColumnCnt(Scf *scf, unsigned int *count);
int StarRecSCF_GetColumnDefinitionByIndex(Scf *scf, int index, char **name, int *size, int *type);
int StarRecSCF_GetColumnDefinitionByName(Scf *scf, const char *name, int *index, int *type);
int StarRecSCF_GetColumnDataByIndex(Scf *scf, int index, char **text, int *size);
int StarRecSCF_GetSeparator(Scf *scf, unsigned char *separator);
int sSCFService_CmpFileName() __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_EvaluateSCFError(SetSvc *s, Scf *scf, ScfState *state, const char *name, int *valid)
    __asm__("FUN_00027b54");
void sSCFService_FreeFile(ScfFile *file) __asm__("FUN_00027cc8");
int sSCFService_BuildFilePath(SetSvc *s, const char *key, const char *name, char **path) __asm__("FUN_00028020");
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, void *list)
__asm__("FUN_000257c8");
int sSCFService_LoadFileCallback(SetSvc *s, SetCall *call) __asm__("FUN_00028ae4");

static const char invalidMessage[] __attribute__((aligned(4))) = "sSCFService_LoadFileCallback(): invalid message.";
static const char invalidMessageType[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): invalid message type.";
static const char searchFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): StarRec_LL_search() failed.";
const char scfDirNameKey[] __asm__("d_0004cc80") __attribute__((visibility("hidden"), aligned(4))) = "scf_dirname";
static const char buildFilePathFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): sSCFService_BuildFilePath() failed.";
static const char ioSeekFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): StarRec_IoSeek() failed.";
static const char ioTellFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): StarRec_IoTell() failed.";
static const char invalidFileSize[] __attribute__((aligned(4))) = "sSCFService_LoadFileCallback(): invalid file size.";
static const char initInvalidParameter[] __attribute__((aligned(4))) =
    "sSCFService_InitFileStruct(): invalid parameter.";
static const char initCallocFailed[] __attribute__((aligned(4))) =
    "sSCFService_InitFileStruct(): StarRec_PAL_calloc() failed.";
static const char initStrcpyFailed[] __attribute__((aligned(4))) =
    "sSCFService_InitFileStruct(): StarRec_PAL_strcpy() failed.";
static const char initListFailed[] __attribute__((aligned(4))) =
    "sSCFService_InitFileStruct(): StarRec_LL_init() failed.";
static const char initFileFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): sSCFService_InitFileStruct() failed.";
static const char checkInvalidParameter[] __attribute__((aligned(4))) =
    "sSCFService_CheckColumnsToLoad(): invalid parameter.";
static const char checkCallocFailed[] __attribute__((aligned(4))) =
    "sSCFService_CheckColumnsToLoad(): StarRec_PAL_calloc() failed.";
static const char checkStrcpyFailed[] __attribute__((aligned(4))) =
    "sSCFService_CheckColumnsToLoad(): StarRec_PAL_strcpy() failed.";
static const char checkAddFailed[] __attribute__((aligned(4))) =
    "sSCFService_CheckColumnsToLoad(): StarRec_LL_addLast() failed.";
static const char checkColumnsFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): sSCFService_CheckColumnsToLoad() failed.";
static const char headerInvalidParameter[] __attribute__((aligned(4))) =
    "sSCFService_GetHeaderInfo(): invalid parameter.";
static const char headerCallocFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetHeaderInfo(): StarRec_PAL_calloc() failed.";
static const char headerStrcpyFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetHeaderInfo(): StarRec_PAL_strcpy() failed.";
static const char getHeaderFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): sSCFService_GetHeaderInfo() failed.";
static const char keysInvalidParameter[] __attribute__((aligned(4))) = "sSCFService_GetKeys(): invalid parameter.";
static const char keysRegisterFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeys(): StarRecSCF_RegisterKey() failed.";
static const char keysGetAllFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeys(): StarRecSCF_GetAllKeys() failed.";
static const char keysCallocFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeys(): StarRec_PAL_calloc() failed.";
static const char keysStrcpyFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeys(): StarRec_PAL_strcpy() failed.";
static const char keysGetInfoFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeys(): StarRecSCF_GetKeyInfo() failed.";
static const char keysAddFailed[] __attribute__((aligned(4))) = "sSCFService_GetKeys(): StarRec_LL_addLast() failed.";
static const char keysEvaluateFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeys(): sSCFService_EvaluateSCFError() failed.";
static const char keysNextLineFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetKeys(): StarRecSCF_CheckNextLine() failed.";
static const char getKeysFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): sSCFService_GetKeys() failed.";
static const char columnInvalidParameter[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDef(): invalid parameter.";
static const char columnCountFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDef(): StarRecSCF_GetColumnCnt() failed.";
static const char columnCallocFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDef(): StarRec_PAL_calloc() failed.";
static const char columnByIndexFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDef(): StarRecSCF_GetColumnDefinitionByIndex() failed.";
static const char columnAddFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDef(): StarRec_LL_addLast() failed.";
static const char columnByNameFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDef(): StarRecSCF_GetColumnDefinitionByName() failed.";
static const char columnGetNextFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDef(): StarRec_LL_getNext() failed.";
static const char columnGetFirstFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetColumnDef(): StarRec_LL_getFirst() failed.";
static const char getColumnDefFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): sSCFService_GetColumnDef() failed.";
static const char getSeparatorFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): StarRecSCF_GetSeparator() failed.";
static const char dataInvalidParameter[] __attribute__((aligned(4))) = "sSCFService_GetData(): invalid parameter.";
static const char dataSizeFailed[] __attribute__((aligned(4))) = "sSCFService_GetData(): StarRec_LL_size() failed.";
static const char dataInitFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetData(): StarRec_DynArray_Init() failed.";
static const char dataTellFailed[] __attribute__((aligned(4))) = "sSCFService_GetData(): StarRec_IoTell() failed.";
static const char dataSetFailed[] __attribute__((aligned(4))) = "sSCFService_GetData(): StarRec_DynArray_Set() failed.";
static const char dataGetTextFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetData(): StarRecSCF_GetColumnDataByIndex() failed.";
static const char dataNoMemory[] __attribute__((aligned(4))) = "sSCFService_GetData(): no memory available.";
static const char dataGetFailed[] __attribute__((aligned(4))) = "sSCFService_GetData(): StarRec_DynArray_Get() failed.";
static const char dataIncFailed[] __attribute__((aligned(4))) = "sSCFService_GetData(): StarRec_DynArray_Inc() failed.";
static const char dataEvaluateFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetData(): sSCFService_EvaluateSCFError() failed.";
static const char getDataFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): sSCFService_GetData() failed.";
static const char closeFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): StarRecSCF_Close() failed.";
static const char addFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): StarRec_LL_addLast() failed.";
static const char errorKey[] __attribute__((aligned(4))) = "load_file_error";
static const char sendRespFailed[] __attribute__((aligned(4))) =
    "sSCFService_LoadFileCallback(): sSCFService_SendGCFResp() failed.";

static __inline__ __attribute__((always_inline))
int sSCFService_InitFileStruct(SetSvc *s, const char *name, ScfFile **out)
{
    int ret = 0;
    ScfFile *file;

    if (s == NULL) {
        ret = 2;
    } else if (out == NULL || *out != NULL || name == NULL) {
        CDispatcher_SendError2Router(s->disp, initInvalidParameter);
        ret = 3;
    } else {
        file = internStarRec_PAL_calloc(1, sizeof(ScfFile));
        if (file == NULL) {
            CDispatcher_SendError2Router(s->disp, initCallocFailed);
            ret = 6;
        } else if ((file->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1)) == NULL) {
            CDispatcher_SendError2Router(s->disp, initCallocFailed);
            ret = 6;
        } else if (StarRec_PAL_strcpy(file->name, name) == NULL) {
            CDispatcher_SendError2Router(s->disp, initStrcpyFailed);
            ret = 1;
        } else if (StarRec_LL_init(&file->columns) != 0) {
            CDispatcher_SendError2Router(s->disp, initListFailed);
            ret = 1;
        } else if (StarRec_LL_init(&file->keys) != 0) {
            CDispatcher_SendError2Router(s->disp, initListFailed);
            ret = 1;
        } else {
            file->separator = ';';
            file->lines = NULL;
            *out = file;
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline))
int sSCFService_CheckColumnsToLoad(SetSvc *svc, ScfFile *file, GCFFV *columns, int *all)
{
    int ret = 0;
    SetSvc *s;
    int count = 0;
    GCFFV *it;
    ScfColumn *column;

    if (svc == NULL) {
        ret = 2;
    } else if (s = svc, file == NULL || columns == NULL || all == NULL) {
        CDispatcher_SendError2Router(s->disp, checkInvalidParameter);
        ret = 3;
    } else {
        it = columns->value.list;
        while (it != NULL) {
            if (it->type == 2) {
                if (StarRec_PAL_strcmp(it->value.text, scfAllColumns) == 0) {
                    if (count == 0) {
                        *all = 1;
                    } else {
                        ret = 4;
                    }
                    it = NULL;
                } else {
                    column = internStarRec_PAL_calloc(1, sizeof(ScfColumn));
                    if (column == NULL) {
                        CDispatcher_SendError2Router(s->disp, checkCallocFailed);
                        ret = 6;
                    } else if ((column->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(it->value.text) + 1,
                            1)) == NULL) {
                        CDispatcher_SendError2Router(s->disp, checkCallocFailed);
                        ret = 6;
                    } else if (StarRec_PAL_strcpy(column->name, it->value.text) == NULL) {
                        CDispatcher_SendError2Router(s->disp, checkStrcpyFailed);
                        ret = 1;
                    } else if (StarRec_LL_addLast(file->columns, column) != 0) {
                        CDispatcher_SendError2Router(s->disp, checkAddFailed);
                        ret = 1;
                    } else {
                        column->type = 0;
                        column->index = 0;
                        count++;
                        it = it->next;
                    }
                }
            } else {
                ret = 4;
            }
            if (ret != 0) {
                it = NULL;
            }
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline))
int sSCFService_GetHeaderInfo(SetSvc *svc, Scf *scf, ScfHeader *header)
{
    int ret = 0;
    SetSvc *s;
    ScfHeader info;

    if (svc == NULL) {
        ret = 2;
    } else if (s = svc, header == NULL || scf == NULL) {
        CDispatcher_SendError2Router(s->disp, headerInvalidParameter);
        ret = 3;
    } else if (StarRecSCF_GetHeaderInformation(scf, &info.identifier, &info.major, &info.minor, &info.language,
            &info.version, &info.comment) != 0) {
        ret = 5;
    } else if ((header->identifier = internStarRec_PAL_calloc(StarRec_PAL_strlen(info.identifier) + 1, 1)) == NULL) {
        CDispatcher_SendError2Router(s->disp, headerCallocFailed);
        ret = 6;
    } else if (StarRec_PAL_strcpy(header->identifier, info.identifier) == NULL) {
        CDispatcher_SendError2Router(s->disp, headerStrcpyFailed);
        ret = 1;
    } else if ((header->language = internStarRec_PAL_calloc(StarRec_PAL_strlen(info.language) + 1, 1)) == NULL) {
        CDispatcher_SendError2Router(s->disp, headerCallocFailed);
        ret = 6;
    } else if (StarRec_PAL_strcpy(header->language, info.language) == NULL) {
        CDispatcher_SendError2Router(s->disp, headerStrcpyFailed);
        ret = 1;
    } else if ((header->version = internStarRec_PAL_calloc(StarRec_PAL_strlen(info.version) + 1, 1)) == NULL) {
        CDispatcher_SendError2Router(s->disp, headerCallocFailed);
        ret = 6;
    } else if (StarRec_PAL_strcpy(header->version, info.version) == NULL) {
        CDispatcher_SendError2Router(s->disp, headerStrcpyFailed);
        ret = 1;
    } else {
        if (info.comment == NULL) {
            info.comment = (char *)emptyText;
        }
        if ((header->comment = internStarRec_PAL_calloc(StarRec_PAL_strlen(info.comment) + 1, 1)) == NULL) {
            CDispatcher_SendError2Router(s->disp, headerCallocFailed);
            ret = 6;
        } else if (StarRec_PAL_strcpy(header->comment, info.comment) == NULL) {
            CDispatcher_SendError2Router(s->disp, headerStrcpyFailed);
            ret = 1;
        } else {
            header->major = info.major;
            header->minor = info.minor;
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline))
int sSCFService_GetKeys(SetSvc *svc, ScfFile *file, Scf *scf)
{
    unsigned int ret = 0;
    SetSvc *s;
    unsigned int count = 0;
    char **keys = NULL;
    ScfState state = SCF_NEXT_LINE;
    int size = 0;
    int valid = 1;
    unsigned int i;
    ScfKey *key;

    if (svc == NULL) {
        ret = 2;
    } else if (s = svc, file == NULL || scf == NULL) {
        CDispatcher_SendError2Router(s->disp, keysInvalidParameter);
        ret = 3;
    } else if (StarRecSCF_RegisterKey(scf, scfAllColumns) != 0) {
        CDispatcher_SendError2Router(s->disp, keysRegisterFailed);
        ret = 1;
    } else {
        do {
            state = StarRecSCF_CheckNextLine(scf);
            switch (state) {
            case SCF_NEXT_LINE:
                file->lineCount = 1;
            case SCF_END:
                state = SCF_END;
                if (StarRecSCF_GetAllKeys(scf, &keys, &count) != 0) {
                    CDispatcher_SendError2Router(s->disp, keysGetAllFailed);
                    ret = 1;
                } else {
                    for (i = 0; i < count && ret == 0; i++) {
                        key = internStarRec_PAL_calloc(1, sizeof(ScfKey));
                        if (key == NULL) {
                            CDispatcher_SendError2Router(s->disp, keysCallocFailed);
                            ret = 1;
                        } else if ((key->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(*keys) + 1, 1)) == NULL) {
                            CDispatcher_SendError2Router(s->disp, keysCallocFailed);
                            ret = 1;
                        } else if (StarRec_PAL_strcpy(key->name, *keys) == NULL) {
                            CDispatcher_SendError2Router(s->disp, keysStrcpyFailed);
                            ret = 1;
                        } else if (StarRecSCF_GetKeyInfo(scf, *keys, &key->info, &size) != 0) {
                            CDispatcher_SendError2Router(s->disp, keysGetInfoFailed);
                            ret = 1;
                        } else if (StarRec_LL_addLast(file->keys, key) != 0) {
                            CDispatcher_SendError2Router(s->disp, keysAddFailed);
                            ret = 1;
                        } else {
                            size = 0;
                            keys++;
                        }
                    }
                }
                break;
            case SCF_FORMAT_ERROR:
                ret = sSCFService_EvaluateSCFError(s, scf, &state, file->name, &valid);
                if (ret != 0) {
                    CDispatcher_SendError2Router(s->disp, keysEvaluateFailed);
                } else if (state != SCF_NEXT_LINE) {
                    ret = 1;
                }
                break;
            default:
                CDispatcher_SendError2Router(s->disp, keysNextLineFailed);
                ret = 1;
                break;
            }
        } while (state == SCF_NEXT_LINE && ret == 0);
    }
    return ret;
}

static __inline__ __attribute__((always_inline))
int sSCFService_GetColumnDef(SetSvc *svc, ScfFile *file, Scf *scf, int all)
{
    int ret = 0;
    SetSvc *s;
    unsigned int count = 0;
    int size = 0;
    ScfColumn *column = NULL;
    unsigned int i;
    int r;

    if (svc == NULL) {
        ret = 2;
    } else if (s = svc, file == NULL || scf == NULL) {
        CDispatcher_SendError2Router(s->disp, columnInvalidParameter);
        ret = 3;
    } else {
        r = StarRec_LL_getFirst(file->columns, &column);
        if (r == 3) {
            if (all == 1) {
                if (StarRecSCF_GetColumnCnt(scf, &count) != 0) {
                    CDispatcher_SendError2Router(s->disp, columnCountFailed);
                    ret = 1;
                } else {
                    for (i = 0; i < count && ret == 0; i++) {
                        column = internStarRec_PAL_calloc(1, sizeof(ScfColumn));
                        if (column == NULL) {
                            CDispatcher_SendError2Router(s->disp, columnCallocFailed);
                            ret = 1;
                        } else if (StarRecSCF_GetColumnDefinitionByIndex(scf, i + 1, &column->name, &size,
                                &column->type) != 0) {
                            CDispatcher_SendError2Router(s->disp, columnByIndexFailed);
                            ret = 1;
                        } else {
                            column->index = i + 1;
                            size = 0;
                            if (StarRec_LL_addLast(file->columns, column) != 0) {
                                CDispatcher_SendError2Router(s->disp, columnAddFailed);
                                ret = 1;
                            }
                        }
                    }
                }
            }
        } else if (r == 0) {
            while (r == 0 && ret == 0) {
                int q = StarRecSCF_GetColumnDefinitionByName(scf, column->name, &column->index, &column->type);
                if (q != 0) {
                    if (q == 10) {
                        ret = 4;
                    } else {
                        CDispatcher_SendError2Router(s->disp, columnByNameFailed);
                        ret = 1;
                    }
                } else {
                    count++;
                    r = StarRec_LL_getNext(file->columns, &column);
                    if (r != 0 && r != 3) {
                        CDispatcher_SendError2Router(s->disp, columnGetNextFailed);
                        ret = 1;
                    }
                }
            }
        } else {
            CDispatcher_SendError2Router(s->disp, columnGetFirstFailed);
            ret = 1;
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline))
int sSCFService_GetData(SetSvc *svc, ScfFile *file, Scf *scf, IoFile *io, int fileSize)
{
    unsigned int ret = 0;
    SetSvc *s;
    unsigned int columnCount = 0;
    ScfState state = SCF_NEXT_LINE;
    DynArray *array = NULL;
    int size = 0;
    char *text = NULL;
    int start = 0;
    int offset = 0;
    unsigned int capacity = 0;
    int valid = 1;
    unsigned int i;
    unsigned int n;

    if (svc == NULL) {
        ret = 2;
    } else if (s = svc, file == NULL || scf == NULL) {
        CDispatcher_SendError2Router(s->disp, dataInvalidParameter);
        ret = 3;
    } else if (StarRec_LL_size(file->columns, &columnCount) != 0) {
        CDispatcher_SendError2Router(s->disp, dataSizeFailed);
        ret = 1;
    } else if (StarRec_DynArray_Init(&file->lines, columnCount) != 0) {
        CDispatcher_SendError2Router(s->disp, dataInitFailed);
        ret = 1;
    } else if (StarRec_IoTell(io, &start) != 0) {
        CDispatcher_SendError2Router(s->disp, dataTellFailed);
        ret = 1;
    } else {
        for (i = 0; i < columnCount && ret == 0; i++) {
            if (StarRec_DynArray_Init(&array, 10) != 0) {
                CDispatcher_SendError2Router(s->disp, dataInitFailed);
                ret = 1;
            } else {
                capacity = 10;
                if (StarRec_DynArray_Set(file->lines, i, array) != 0) {
                    CDispatcher_SendError2Router(s->disp, dataSetFailed);
                    ret = 1;
                }
            }
        }
        if (ret == 0) {
            if (file->lineCount != 0) {
                do {
                    if (valid == 1) {
                        for (i = 0; i < columnCount && ret == 0; i++) {
                            size = 0;
                            if (StarRecSCF_GetColumnDataByIndex(scf, i + 1, &text, &size) != 0) {
                                CDispatcher_SendError2Router(s->disp, dataGetTextFailed);
                                ret = 1;
                            } else {
                                if (text == NULL) {
                                    text = internStarRec_PAL_calloc(1, 1);
                                    if (text == NULL) {
                                        CDispatcher_SendError2Router(s->disp, dataNoMemory);
                                        ret = 6;
                                    }
                                }
                                if (ret == 0) {
                                    if (StarRec_DynArray_Get(file->lines, i, &array) != 0) {
                                        CDispatcher_SendError2Router(s->disp, dataGetFailed);
                                        ret = 1;
                                    } else if (StarRec_DynArray_Set(array, file->lineCount - 1, text) != 0) {
                                        CDispatcher_SendError2Router(s->disp, dataSetFailed);
                                        ret = 1;
                                    }
                                }
                            }
                        }
                    }
                    state = StarRecSCF_CheckNextLine(scf);
                    switch (state) {
                    case SCF_NEXT_LINE:
                        valid = 1;
                        if (file->lineCount == capacity) {
                            if (StarRec_IoTell(io, &offset) != 0) {
                                CDispatcher_SendError2Router(s->disp, dataTellFailed);
                                ret = 1;
                            } else {
                                n = file->lineCount * ((fileSize - offset) / (offset - start));
                                if (n < 10) {
                                    n = 10;
                                }
                                for (i = 0; i < columnCount && ret == 0; i++) {
                                    if (StarRec_DynArray_Get(file->lines, i, &array) != 0) {
                                        CDispatcher_SendError2Router(s->disp, dataGetFailed);
                                        ret = 1;
                                    } else if (StarRec_DynArray_Inc(array, n) != 0) {
                                        CDispatcher_SendError2Router(s->disp, dataIncFailed);
                                        ret = 1;
                                    }
                                }
                                if (ret == 0) {
                                    capacity += n;
                                }
                            }
                        }
                        file->lineCount++;
                        break;
                    case SCF_END:
                        break;
                    case SCF_FORMAT_ERROR:
                        ret = sSCFService_EvaluateSCFError(s, scf, &state, file->name, &valid);
                        if (ret != 0) {
                            CDispatcher_SendError2Router(s->disp, dataEvaluateFailed);
                        } else if (state != SCF_NEXT_LINE) {
                            ret = 1;
                        }
                        break;
                    default:
                        CDispatcher_SendError2Router(s->disp, dataEvaluateFailed);
                        ret = 1;
                        break;
                    }
                } while (state == SCF_NEXT_LINE && ret == 0);
            }
        }
    }
    return ret;
}

int sSCFService_LoadFileCallback(SetSvc *svc, SetCall *call)
{
    SetSvc *s;
    const char *status = scfOk;
    int ret = 0;
    char *name = NULL;
    char *path = NULL;
    ScfFile *file = NULL;
    IoFile *io = NULL;
    Scf *scf = NULL;
    GCFFV *columns = NULL;
    int all = 0;
    ScfFile *found = NULL;
    int size = 0;
    int r;

    if (svc == NULL) {
        ret = 1;
    } else if (s = svc, call == NULL) {
        CDispatcher_SendError2Router(svc->disp, invalidMessage);
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(svc->disp, invalidMessageType);
        ret = 1;
    } else {
        if (GCFStruct_GetString(call, fileNameKey, &name) != 0) {
            status = scfInvalidValue;
        } else if (GCFStruct_GetNextFV4Name(call->values, scfColumnNames, &columns) != 0) {
            status = scfInvalidValue;
        } else if (columns == NULL || columns->type != 5) {
            status = scfInvalidValue;
        } else {
            r = StarRec_LL_search(s->files, &found, name, sSCFService_CmpFileName);
            if (r != 3) {
                if (r == 0) {
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(s->disp, searchFailed);
                    status = scfError;
                }
            } else if (sSCFService_BuildFilePath(s, scfDirNameKey, name, &path) != 0) {
                CDispatcher_SendError2Router(s->disp, buildFilePathFailed);
                status = scfError;
            } else if (StarRec_IoFileInit(&io, path, 1, 2) != 0) {
                status = scfInvalidFile;
            } else if (StarRec_IoSeek(io, 0, 2) != 0) {
                CDispatcher_SendError2Router(s->disp, ioSeekFailed);
                status = scfError;
            } else if (StarRec_IoTell(io, &size) != 0) {
                CDispatcher_SendError2Router(s->disp, ioTellFailed);
                status = scfError;
            } else if (size <= 0) {
                CDispatcher_SendError2Router(s->disp, invalidFileSize);
                status = scfInvalidFile;
            } else if (StarRec_IoSeek(io, 0, 0) != 0) {
                CDispatcher_SendError2Router(s->disp, ioSeekFailed);
                status = scfError;
            } else if (StarRecSCF_Open(&scf, io, scfUtf8) != 0) {
                scf = NULL;
                status = scfInvalidFile;
            } else if (sSCFService_InitFileStruct(s, name, &file) != 0) {
                CDispatcher_SendError2Router(s->disp, initFileFailed);
                status = scfError;
            } else {
                r = sSCFService_CheckColumnsToLoad(s, file, columns, &all);
                if (r != 0) {
                    if (r == 4) {
                        status = scfInvalidValue;
                    } else {
                        CDispatcher_SendError2Router(s->disp, checkColumnsFailed);
                        status = scfError;
                    }
                } else {
                    r = sSCFService_GetHeaderInfo(s, scf, &file->header);
                    if (r != 0) {
                        if (r == 5) {
                            status = scfInvalidFile;
                        } else {
                            CDispatcher_SendError2Router(s->disp, getHeaderFailed);
                            status = scfError;
                        }
                    } else if (sSCFService_GetKeys(s, file, scf) != 0) {
                        CDispatcher_SendError2Router(s->disp, getKeysFailed);
                        status = scfError;
                    } else {
                        r = sSCFService_GetColumnDef(s, file, scf, all);
                        if (r != 0) {
                            if (r == 4) {
                                status = scfInvalidValue;
                            } else {
                                CDispatcher_SendError2Router(s->disp, getColumnDefFailed);
                                status = scfError;
                            }
                        } else if (StarRecSCF_GetSeparator(scf, &file->separator) != 0) {
                            CDispatcher_SendError2Router(s->disp, getSeparatorFailed);
                            status = scfError;
                        } else if (sSCFService_GetData(s, file, scf, io, size) != 0) {
                            CDispatcher_SendError2Router(s->disp, getDataFailed);
                            status = scfError;
                        } else if (StarRecSCF_Close(scf) != 0) {
                            CDispatcher_SendError2Router(s->disp, closeFailed);
                            scf = NULL;
                            status = scfError;
                        } else {
                            scf = NULL;
                            if (StarRec_IoFileClose(&io) != 0) {
                                CDispatcher_SendError2Router(s->disp, closeFailed);
                                status = scfError;
                            } else if (StarRec_LL_addLast(s->files, file) != 0) {
                                CDispatcher_SendError2Router(s->disp, addFailed);
                                status = scfError;
                            }
                        }
                    }
                }
            }
            if (ret != 0) {
                status = scfError;
            }
        }
        if (sSCFService_SendGCFResp(s, call, errorKey, status, NULL) != 0) {
            CDispatcher_SendError2Router(s->disp, sendRespFailed);
            ret = 1;
        }
        if (StarRec_PAL_strcmp(scfOk, status) != 0 || ret != 0) {
            if (file != NULL) {
                if (StarRec_LL_seek(s->files, file) == 0) {
                    StarRec_LL_remove(s->files, file);
                }
                sSCFService_FreeFile(file);
            }
            if (scf != NULL) {
                StarRecSCF_Close(scf);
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
