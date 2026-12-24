#include "scp.h"

typedef struct SetCall {
    int messageType;
} SetCall;

typedef struct ScfHeader {
    const char *name;
    int major;
    int minor;
    const char *charset;
    const char *language;
    const char *territory;
} ScfHeader;

typedef struct ScfFile {
    int a0[2];
    ScfHeader header;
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

static const char kInvalidMessage[] __attribute__((aligned(4))) =
    "sSCFService_GetHeaderInfoCallback(): invalid message.";
static const char kInvalidType[] __attribute__((aligned(4))) =
    "sSCFService_GetHeaderInfoCallback(): invalid message type.";
static const char kListInit[] __attribute__((aligned(4))) =
    "sSCFService_InitializeGetHeaderFVList(): StarRec_LL_init() failed.";
static const char kHeaderName[] __attribute__((aligned(4))) = "header_name";
static const char kInitFV[] __attribute__((aligned(4))) =
    "sSCFService_InitializeGetHeaderFVList(): GCFStruct_InitFV() failed.";
const char emptyText[] __asm__("d_0004aabc") __attribute__((aligned(4), visibility("hidden"))) = "";
static const char kAddLast[] __attribute__((aligned(4))) =
    "sSCFService_InitializeGetHeaderFVList(): StarRec_LL_addLast() failed.";
static const char kVersionMajor[] __attribute__((aligned(4))) = "header_version_major";
static const char kVersionMinor[] __attribute__((aligned(4))) = "header_version_minor";
static const char kCharset[] __attribute__((aligned(4))) = "charset";
static const char kLanguageCode[] __attribute__((aligned(4))) = "language_code";
static const char kTerritoryCode[] __attribute__((aligned(4))) = "territory_code";
static const char kInitList[] __attribute__((aligned(4))) =
    "sSCFService_GetHeaderInfoCallback(): sSCFService_InitializeGetHeaderFVList() failed.";
static const char kSearch[] __attribute__((aligned(4))) =
    "sSCFService_GetHeaderInfoCallback(): StarRec_LL_search() failed.";
static const char kSetString[] __attribute__((aligned(4))) =
    "sSCFService_GetHeaderInfoCallback(): GCFStruct_setFVValueString() failed.";
static const char kSetInteger[] __attribute__((aligned(4))) =
    "sSCFService_GetHeaderInfoCallback(): GCFStruct_setFVValueInteger() failed.";
static const char kRespKey[] __attribute__((aligned(4))) = "get_header_info_error";
const char sendRespFailed[] __asm__("d_0004acac") __attribute__((aligned(4), visibility("hidden"))) =
    "sSCFService_GetSeparatorCallback(): sSCFService_SendGCFResp() failed.";
const char deInitFailed[] __asm__("d_0004acf4") __attribute__((aligned(4), visibility("hidden"))) =
    "sSCFService_GetSeparatorCallback(): StarRec_LL_deInit() failed.";

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_InitFV(void **fv, const char *name);
int GCFStruct_setFVValueInteger(void *fv, int value);
int GCFStruct_setFVValueString(void *fv, const char *value);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_GetString(SetCall *call, const char *name, char **value);
int StarRec_LL_init(void **list);
int StarRec_LL_deInit(void **list);
int StarRec_LL_addLast(void *list, void *item);
int StarRec_LL_getFirst(void *list, void *item);
int StarRec_LL_getNext(void *list, void *item);
int StarRec_LL_search(void *list, void *found, const char *key, int (*cmp)());
int sSCFService_CmpFileName() __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, void *list)
    __asm__("FUN_000257c8");
int sSCFService_GetHeaderInfoCallback(SetSvc *s, SetCall *call) __asm__("FUN_00025cbc");

static __inline__ __attribute__((always_inline)) int sSCFService_InitializeGetHeaderFVList(
    SetSvc *s, void **list, void **nameFv, void **majorFv, void **minorFv, void **charsetFv,
    void **languageFv, void **territoryFv)
{
    int ret = 0;

    if (StarRec_LL_init(list) != 0) {
        CDispatcher_SendError2Router(s->disp, kListInit);
        ret = 1;
    } else if (GCFStruct_InitFV(nameFv, kHeaderName) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (GCFStruct_setFVValueString(*nameFv, emptyText) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (StarRec_LL_addLast(*list, *nameFv) != 0) {
        CDispatcher_SendError2Router(s->disp, kAddLast);
        ret = 1;
    } else if (GCFStruct_InitFV(majorFv, kVersionMajor) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (GCFStruct_setFVValueInteger(*majorFv, 0) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (StarRec_LL_addLast(*list, *majorFv) != 0) {
        CDispatcher_SendError2Router(s->disp, kAddLast);
        ret = 1;
    } else if (GCFStruct_InitFV(minorFv, kVersionMinor) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (GCFStruct_setFVValueInteger(*minorFv, 0) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (StarRec_LL_addLast(*list, *minorFv) != 0) {
        CDispatcher_SendError2Router(s->disp, kAddLast);
        ret = 1;
    } else if (GCFStruct_InitFV(charsetFv, kCharset) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (GCFStruct_setFVValueString(*charsetFv, emptyText) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (StarRec_LL_addLast(*list, *charsetFv) != 0) {
        CDispatcher_SendError2Router(s->disp, kAddLast);
        ret = 1;
    } else if (GCFStruct_InitFV(languageFv, kLanguageCode) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (GCFStruct_setFVValueString(*languageFv, emptyText) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (StarRec_LL_addLast(*list, *languageFv) != 0) {
        CDispatcher_SendError2Router(s->disp, kAddLast);
        ret = 1;
    } else if (GCFStruct_InitFV(territoryFv, kTerritoryCode) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (GCFStruct_setFVValueString(*territoryFv, emptyText) != 0) {
        CDispatcher_SendError2Router(s->disp, kInitFV);
        ret = 1;
    } else if (StarRec_LL_addLast(*list, *territoryFv) != 0) {
        CDispatcher_SendError2Router(s->disp, kAddLast);
        ret = 1;
    }
    if (ret != 0) {
        if (*nameFv != NULL) {
            GCFStruct_FreeFV(*nameFv);
        }
        if (*majorFv != NULL) {
            GCFStruct_FreeFV(*majorFv);
        }
        if (*minorFv != NULL) {
            GCFStruct_FreeFV(*minorFv);
        }
        if (*charsetFv != NULL) {
            GCFStruct_FreeFV(*charsetFv);
        }
        if (*languageFv != NULL) {
            GCFStruct_FreeFV(*languageFv);
        }
        if (*territoryFv != NULL) {
            GCFStruct_FreeFV(*territoryFv);
        }
        if (*list != NULL) {
            StarRec_LL_deInit(list);
            *list = NULL;
        }
    }
    return ret;
}

int sSCFService_GetHeaderInfoCallback(SetSvc *s, SetCall *call)
{
    const char *status = scfOk;
    int ret = 0;
    void *item = NULL;
    void *list = NULL;
    char *name = NULL;
    ScfFile *file = NULL;
    void *nameFv = NULL;
    void *majorFv = NULL;
    void *minorFv = NULL;
    void *charsetFv = NULL;
    void *languageFv = NULL;
    void *territoryFv = NULL;
    SetSvc *d;
    ScfHeader *header;
    int r;

    if (s == NULL) {
        ret = 1;
    } else if (d = s, call == NULL) {
        CDispatcher_SendError2Router(s->disp, kInvalidMessage);
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, kInvalidType);
        ret = 1;
    } else if (sSCFService_InitializeGetHeaderFVList(d, &list, &nameFv, &majorFv, &minorFv, &charsetFv,
                                                      &languageFv, &territoryFv) != 0) {
        CDispatcher_SendError2Router(d->disp, kInitList);
        ret = 1;
    } else {
        if (GCFStruct_GetString(call, fileNameKey, &name) != 0) {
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
                header = &file->header;
                if (GCFStruct_setFVValueString(nameFv, header->name) != 0) {
                    CDispatcher_SendError2Router(d->disp, kSetString);
                    ret = 1;
                } else if (GCFStruct_setFVValueInteger(majorFv, header->major) != 0) {
                    CDispatcher_SendError2Router(d->disp, kSetInteger);
                    ret = 1;
                } else if (GCFStruct_setFVValueInteger(minorFv, header->minor) != 0) {
                    CDispatcher_SendError2Router(d->disp, kSetInteger);
                    ret = 1;
                } else if (GCFStruct_setFVValueString(charsetFv, header->charset) != 0) {
                    CDispatcher_SendError2Router(d->disp, kSetString);
                    ret = 1;
                } else if (GCFStruct_setFVValueString(languageFv, header->language) != 0) {
                    CDispatcher_SendError2Router(d->disp, kSetString);
                    ret = 1;
                } else if (GCFStruct_setFVValueString(territoryFv, header->territory) != 0) {
                    CDispatcher_SendError2Router(d->disp, kSetString);
                    ret = 1;
                }
            }
        }
        if (ret != 0) {
            status = scfError;
        }
        if (sSCFService_SendGCFResp(d, call, kRespKey, status, list) != 0) {
            CDispatcher_SendError2Router(d->disp, sendRespFailed);
            ret = 1;
            item = NULL;
            r = StarRec_LL_getFirst(list, &item);
            while (r == 0) {
                GCFStruct_FreeFV(item);
                r = StarRec_LL_getNext(list, &item);
            }
        }
        if (StarRec_LL_deInit(&list) != 0) {
            CDispatcher_SendError2Router(d->disp, deInitFailed);
            ret = 1;
        }
    }
    return ret;
}
