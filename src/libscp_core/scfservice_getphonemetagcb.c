#include "scp.h"

typedef struct DynString {
    char *text;
} DynString;

typedef struct SetCall {
    int messageType;
} SetCall;

typedef struct GCFFV GCFFV;

typedef struct ScfColumn {
    const char *name;
    int index;
} ScfColumn;

typedef struct ScfHeader {
    const char *name;
    const char *value;
} ScfHeader;

typedef struct ScfFile {
    int a0[8];
    void *columns;
    void *headers;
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
extern const char fileNameKey[] __asm__("d_0004a79c") __attribute__((visibility("hidden")));
extern const char scfInvalidValue[] __asm__("d_0004a7a8") __attribute__((visibility("hidden")));
extern const char scfInvalidFile[] __asm__("d_0004a7c4") __attribute__((visibility("hidden")));
extern const char emptyText[] __asm__("d_0004aabc") __attribute__((visibility("hidden")));
extern const char scfSetValueFailed[] __asm__("d_0004b44c") __attribute__((visibility("hidden")));
extern const char scfListInitFailed[] __asm__("d_0004b968") __attribute__((visibility("hidden")));
extern const char scfListAddFailed[] __asm__("d_0004b9a4") __attribute__((visibility("hidden")));
extern const char lineNumberKey[] __asm__("d_0004b9e4") __attribute__((visibility("hidden")));
extern const char scfUnloadFileSearch[] __asm__("d_0004b9fc") __attribute__((visibility("hidden")));
extern const char scfSendRespFailed[] __asm__("d_0004bb50") __attribute__((visibility("hidden")));
extern const char scfListDeInitFailed[] __asm__("d_0004bb94") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_InitFV(GCFFV **fv, const char *name);
int GCFStruct_FreeFV(GCFFV *fv);
int GCFStruct_setFVValueString(GCFFV *fv, const char *value);
int GCFStruct_GetString(SetCall *call, const char *name, char **value);
int GCFStruct_GetIdentifier(SetCall *call, const char *name, char **value);
int GCFStruct_GetInteger(SetCall *call, const char *name, int **value);
int StarRec_LL_init(void **list);
int StarRec_LL_deInit(void **list);
int StarRec_LL_addFirst(void *list, void *item);
int StarRec_LL_search(void *list, void *found, const char *key, int (*cmp)());
int StarRec_DynArray_Get(void *array, int index, void *item);
int dynstring_init(DynString **ds);
int dynstring_deInit(DynString **ds);
int dynstring_append(DynString *ds, const char *format, ...);
int dynstring_nappend(DynString *ds, const char *text, unsigned int len);
int sSCFService_CmpFileName() __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, void *list)
__asm__("FUN_000257c8");
int sSCFService_GetPhonemeTagCallback(SetSvc *s, SetCall *call) __asm__("FUN_0002b2b0");

static const char invalidMessage[] __attribute__((aligned(4))) =
    "sSCFService_GetPhonemeTagCallback(): invalid message.";
static const char invalidMessageType[] __attribute__((aligned(4))) =
    "sSCFService_GetPhonemeTagCallback(): invalid message type.";
static const char phonemeTagKey[] __attribute__((aligned(4))) = "phoneme_tag";
static const char initFVFailed[] __attribute__((aligned(4))) =
    "sSCFService_GetDataCallback(): GCFStruct_InitFV() failed.";
static const char orthoColumnNameKey[] __attribute__((aligned(4))) = "ortho_column_name";
static const char phoColumnNameKey[] __attribute__((aligned(4))) = "pho_column_name";
static const char phoAlphabetKey[] __attribute__((aligned(4))) = "pho_alphabet";
static const char trueText[] __attribute__((aligned(4))) = "true";
static const char falseText[] __attribute__((aligned(4))) = "false";
static const char invalidPhoColumn[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): invalid pho column name.";
static const char searchFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): StarRec_LL_search() failed.";
static const char getFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): StarRec_DynArray_Get() failed.";
static const char noPhonetics[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): no phonetic entry available.";
static const char initFailed[] __attribute__((aligned(4))) = "sSCFService_CreatePhonemeTag(): dynstring_init() failed.";
static const char alphabetPrefix[] __attribute__((aligned(4))) = "PhoneticAlphabet_";
static const char strcpyFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): StarRec_PAL_strcpy() failed.";
static const char strcatFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): StarRec_PAL_strcat() failed.";
static const char nameTooLong[] __attribute__((aligned(4))) = "sSCFService_CreatePhonemeTag(): column name too long.";
static const char defaultAlphabet[] __attribute__((aligned(4))) = "x-StarRec-sampa";
static const char alphabetSearchFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): StarRec_LL_search(pAlphabetKey) failed.";
static const char alphabetInvalid[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag():StarRec_LL_search(pAlphabetKey) returned an invalid element.";
static const char getAlphabetFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): sSCFService_GetPhoAlphabet4Column() failed.";
static const char phonemeAlphabetFormat[] __attribute__((aligned(4))) = "<phoneme alphabet=\"%s\" ph=\"";
static const char appendFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): dynstring_append() failed.";
static const char phonemeStart[] __attribute__((aligned(4))) = "<phoneme ph=\"";
static const char nappendFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): dynstring_nappend() failed.";
static const char phonemeEnd[] __attribute__((aligned(4))) = "\"> %s </phoneme>";
static const char setValueFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): GCFStruct_setFVValueString() failed.";
static const char deInitFailed[] __attribute__((aligned(4))) =
    "sSCFService_CreatePhonemeTag(): dynstring_deInit() failed.";
static const char noPhoneticsStatus[] __attribute__((aligned(4))) = "SCF_SERVICE_NO_PHONETICS";
static const char errorKey[] __attribute__((aligned(4))) = "get_phoneme_tag_error";

static __inline__ __attribute__((always_inline))
int sSCFService_GetPhoAlphabet4Column(ScfFile *file, void *disp,
    const char *phoName, const char **alphabet)
{
    int ret = 0;
    ScfHeader *header = NULL;
    char key[512];
    int r;

    if (alphabet == NULL || phoName == NULL || file == NULL || disp == NULL) {
        ret = 3;
    } else {
        if (StarRec_PAL_strlen(phoName) + 17u <= 511) {
            if (StarRec_PAL_strcpy(key, alphabetPrefix) == NULL) {
                CDispatcher_SendError2Router(disp, strcpyFailed);
                ret = 1;
            } else if (StarRec_PAL_strcat(key, phoName) == NULL) {
                CDispatcher_SendError2Router(disp, strcatFailed);
                ret = 1;
            }
        } else {
            CDispatcher_SendError2Router(disp, nameTooLong);
            ret = 1;
        }
    }
    if (ret == 0) {
        r = StarRec_LL_search(file->headers, &header, key, sSCFService_CmpFileName);
        if (r != 0) {
            if (r == 3) {
                *alphabet = defaultAlphabet;
            } else {
                CDispatcher_SendError2Router(disp, alphabetSearchFailed);
                ret = 1;
            }
        } else if (header != NULL) {
            *alphabet = header->value;
        } else {
            CDispatcher_SendError2Router(disp, alphabetInvalid);
            ret = 1;
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline))
int sSCFService_CreatePhonemeTag(ScfFile *file, int line, const char *orthoName,
    const char *phoName, void *disp, int useAlphabet, GCFFV **fv)
{
    int ret = 0;
    char buf[64] = {0};
    ScfColumn *phoColumn = NULL;
    ScfColumn *orthoColumn = NULL;
    char *phoText = NULL;
    char *orthoText = NULL;
    void *array = NULL;
    DynString *ds = NULL;
    const char *alphabet = NULL;
    int more = 1;
    int run;
    char *p;
    char *prev;
    unsigned char c;
    char *out;
    unsigned int n;
    int r;

    if (fv == NULL || file == NULL || orthoName == NULL || phoName == NULL || *fv == NULL || disp == NULL) {
        ret = 3;
    } else {
        r = StarRec_LL_search(file->columns, &phoColumn, phoName, sSCFService_CmpFileName);
        if (r != 0) {
            if (r == 3) {
                CDispatcher_SendError2Router(disp, invalidPhoColumn);
                ret = 4;
            } else {
                CDispatcher_SendError2Router(disp, searchFailed);
                ret = 1;
            }
        } else if (StarRec_DynArray_Get(file->lines, phoColumn->index - 1, &array) != 0) {
            CDispatcher_SendError2Router(disp, getFailed);
            ret = 1;
        } else if (StarRec_DynArray_Get(array, line - 1, &phoText) != 0) {
            CDispatcher_SendError2Router(disp, getFailed);
            ret = 1;
        } else if (phoText == NULL || *(unsigned char *)phoText == '\0') {
            CDispatcher_SendError2Router(disp, noPhonetics);
            ret = 7;
        } else {
            r = StarRec_LL_search(file->columns, &orthoColumn, orthoName, sSCFService_CmpFileName);
            if (r != 0) {
                if (r == 3) {
                    ret = 4;
                } else {
                    CDispatcher_SendError2Router(disp, searchFailed);
                    ret = 1;
                }
            } else if (StarRec_DynArray_Get(file->lines, orthoColumn->index - 1, &array) != 0) {
                CDispatcher_SendError2Router(disp, getFailed);
                ret = 1;
            } else if (StarRec_DynArray_Get(array, line - 1, &orthoText) != 0) {
                CDispatcher_SendError2Router(disp, getFailed);
                ret = 1;
            }
        }
        if (ret == 0) {
            if (dynstring_init(&ds) != 0) {
                CDispatcher_SendError2Router(disp, initFailed);
                ret = 1;
            } else if (useAlphabet == 1) {
                ret = sSCFService_GetPhoAlphabet4Column(file, disp, phoName, &alphabet);
                if (ret != 0) {
                    CDispatcher_SendError2Router(disp, getAlphabetFailed);
                } else if (dynstring_append(ds, phonemeAlphabetFormat, alphabet) != 0) {
                    CDispatcher_SendError2Router(disp, appendFailed);
                    ret = 1;
                }
            } else if (dynstring_append(ds, phonemeStart) != 0) {
                CDispatcher_SendError2Router(disp, appendFailed);
                ret = 1;
            }
            if (ret == 0) {
                p = phoText;
                prev = p;
                if ((run = more) & (ret == 0)) do {
                    out = buf;
                    n = 0;
                    if (run) do {
                        c = *p;
                        if (c == '\0' || c == ' ') {
                            more = 0;
                        } else {
                            if (c == '"' && *prev != '\\') {
                                *out++ = '\\';
                                n++;
                            }
                            *out++ = *p;
                            n++;
                            prev = p;
                            p++;
                        }
                    } while (more & ({ n + 2 <= sizeof(buf); }));
                    if (dynstring_nappend(ds, buf, n) != 0) {
                        CDispatcher_SendError2Router(disp, nappendFailed);
                        ret = 1;
                    }
                } while (({ run = more; run; }) & ({ ret == 0; }));
                if (ret == 0) {
                    if (dynstring_append(ds, phonemeEnd, orthoText) != 0) {
                        CDispatcher_SendError2Router(disp, appendFailed);
                        ret = 1;
                    } else if (GCFStruct_setFVValueString(*fv, ds->text) != 0) {
                        CDispatcher_SendError2Router(disp, setValueFailed);
                        ret = 1;
                    }
                }
            }
        }
    }
    if (ds != NULL) {
        if (dynstring_deInit(&ds) != 0) {
            CDispatcher_SendError2Router(disp, deInitFailed);
        }
    }
    return ret;
}

int sSCFService_GetPhonemeTagCallback(SetSvc *s, SetCall *call)
{
    int ret = 0;
    SetSvc *d = NULL;
    char *name = NULL;
    int *lineNumber = NULL;
    ScfFile *file = NULL;
    void *list = NULL;
    GCFFV *fv = NULL;
    char *orthoName = NULL;
    char *phoName = NULL;
    char *alphabet = NULL;
    int useAlphabet = 1;
    int res = 0;
    const char *status = scfOk;
    int r;

    if (s == NULL) {
        ret = 1;
    } else if (d = s, call == NULL) {
        CDispatcher_SendError2Router(s->disp, invalidMessage);
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(d->disp, invalidMessageType);
        ret = 1;
    } else if (GCFStruct_InitFV(&fv, phonemeTagKey) != 0) {
        CDispatcher_SendError2Router(d->disp, initFVFailed);
        ret = 1;
    } else if (GCFStruct_setFVValueString(fv, emptyText) != 0) {
        CDispatcher_SendError2Router(d->disp, scfSetValueFailed);
        GCFStruct_FreeFV(fv);
        ret = 1;
    } else if (StarRec_LL_init(&list) != 0) {
        CDispatcher_SendError2Router(d->disp, scfListInitFailed);
        ret = 1;
    } else if (StarRec_LL_addFirst(list, fv) != 0) {
        CDispatcher_SendError2Router(d->disp, scfListAddFailed);
        ret = 1;
    } else {
        if (GCFStruct_GetString(call, fileNameKey, &name) != 0) {
            status = scfInvalidValue;
            res = 1;
        } else if (GCFStruct_GetInteger(call, lineNumberKey, &lineNumber) != 0) {
            status = scfInvalidValue;
            res = 1;
        } else if (GCFStruct_GetString(call, orthoColumnNameKey, &orthoName) != 0) {
            status = scfInvalidValue;
            res = 1;
        } else if (GCFStruct_GetString(call, phoColumnNameKey, &phoName) != 0) {
            status = scfInvalidValue;
            res = 1;
        } else if (GCFStruct_GetIdentifier(call, phoAlphabetKey, &alphabet) != 0) {
            status = scfInvalidValue;
            res = 1;
        } else if (StarRec_PAL_strcmp(alphabet, trueText) == 0) {
            useAlphabet = 1;
        } else if (StarRec_PAL_strcmp(alphabet, falseText) == 0) {
            useAlphabet = 0;
        } else {
            status = scfInvalidValue;
            res = 1;
        }
        if (res == 0) {
            r = StarRec_LL_search(d->files, &file, name, sSCFService_CmpFileName);
            if (r != 0) {
                if (r == 3) {
                    status = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(d->disp, scfUnloadFileSearch);
                    status = scfError;
                }
            } else if (*lineNumber <= 0 || *lineNumber > file->lineCount) {
                status = scfInvalidValue;
            } else {
                res = sSCFService_CreatePhonemeTag(file, *lineNumber, orthoName, phoName, d->disp, useAlphabet, &fv);
                if (res != 0) {
                    if (res == 7) {
                        status = noPhoneticsStatus;
                    } else {
                        status = scfError;
                    }
                }
            }
        }
        if (sSCFService_SendGCFResp(d, call, errorKey, status, list) != 0) {
            CDispatcher_SendError2Router(d->disp, scfSendRespFailed);
            GCFStruct_FreeFV(fv);
            ret = 1;
        }
    }
    if (list != NULL) {
        if (StarRec_LL_deInit(&list) != 0) {
            CDispatcher_SendError2Router(d->disp, scfListDeInitFailed);
        }
    }
    return ret;
}
