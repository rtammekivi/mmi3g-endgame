#include "scp.h"

typedef struct CsvSvc {
    void *disp;
    void *cfg;
} CsvSvc;

typedef struct CsvCall {
    int type;
} CsvCall;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_GetString(void *gcf, const char *name, const char **out);
int GCFStruct_CreateRespHeader(void *call, void **gcf);
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value);
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value);
int GCFStruct_FreeGCFStruct(void *gcf);
int ConfigMgr_GetValueString(void *c, const char *section, const char *key, const char **value, int *len);
int sConfigSvc_GetValueString(CsvSvc *s, CsvCall *call) __asm__("FUN_00010be8");

extern const char errNone[] __attribute__((visibility("hidden")));
extern const char modulePrefix[] __attribute__((visibility("hidden")));
extern const char errNotFound[] __attribute__((visibility("hidden")));
extern const char errDefault[] __attribute__((visibility("hidden")));
extern const char configError[] __attribute__((visibility("hidden")));
extern const char keyName[] __attribute__((visibility("hidden")));

static const char msgInvalid[] __attribute__((aligned(4))) =
    "ConfigSvc_GetValueString_Callback(): invalid message.";
static const char msgInvalidType[] __attribute__((aligned(4))) =
    "ConfigSvc_GetValueString_Callback(): invalid message type.";
static const char msgGetString[] __attribute__((aligned(4))) =
    "ConfigSvc_GetValueString_Callback(): GCFStruct_GetString() failed.";
static const char msgNoMemory[] __attribute__((aligned(4))) =
    "ConfigSvc_GetValueString_Callback(): no memory available.";
static const char msgRespHeader[] __attribute__((aligned(4))) =
    "ConfigSvc_GetValueString_Callback(): GCFStruct_CreateRespHeader() failed.";
const char keyValue[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "key_value";
static const char msgAppendString[] __attribute__((aligned(4))) =
    "ConfigSvc_GetValueString_Callback(): GCFStruct_AppendStringFV() failed.";
static const char msgAppendIdent[] __attribute__((aligned(4))) =
    "ConfigSvc_GetValueString_Callback(): GCFStruct_AppendIdentFV() failed.";
static const char msgSend[] __attribute__((aligned(4))) =
    "ConfigSvc_GetValueString_Callback(): CDispatcher_SendGCFStruct2Router() failed.";

int sConfigSvc_GetValueString(CsvSvc *s, CsvCall *call)
{
    int ret = 0;
    CsvSvc *d = NULL;
    const char *key = NULL;
    const char *err = errNone;
    const char *name = NULL;
    const char *text = NULL;
    int len = 0;
    char *copy = NULL;
    void *resp = NULL;

    if (s == NULL) {
        ret = 1;
    } else {
        d = s;
        if (call == NULL) {
            CDispatcher_SendError2Router(d->disp, msgInvalid);
            ret = 1;
        } else if (call->type != 1) {
            CDispatcher_SendError2Router(d->disp, msgInvalidType);
            ret = 1;
        }
    }
    if (ret == 0) {
        if (GCFStruct_GetString(call, modulePrefix, &key) != 0) {
            CDispatcher_SendError2Router(d->disp, msgGetString);
            ret = 1;
        } else if (GCFStruct_GetString(call, keyName, &name) != 0) {
            CDispatcher_SendError2Router(d->disp, msgGetString);
            ret = 1;
        }
        if (ret == 0) {
            switch (ConfigMgr_GetValueString(d->cfg, key, name, &text, &len)) {
            case 0:
                copy = internStarRec_PAL_calloc(len + 1, 1);
                if (copy == NULL) {
                    CDispatcher_SendError2Router(d->disp, msgNoMemory);
                    ret = 1;
                } else {
                    StarRec_PAL_strncpy(copy, text, len);
                }
                break;
            case 9:
                err = errNotFound;
                break;
            default:
                err = errDefault;
                break;
            }
            if (ret == 0) {
                if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
                    CDispatcher_SendError2Router(d->disp, msgRespHeader);
                    ret = 1;
                } else if (GCFStruct_AppendStringFV(resp, keyValue, copy) != 0) {
                    CDispatcher_SendError2Router(d->disp, msgAppendString);
                    ret = 1;
                } else if (GCFStruct_AppendIdentFV(resp, configError, err) != 0) {
                    CDispatcher_SendError2Router(d->disp, msgAppendIdent);
                    ret = 1;
                } else if (CDispatcher_SendGCFStruct2Router(d->disp, resp) != 0) {
                    CDispatcher_SendError2Router(d->disp, msgSend);
                    ret = 1;
                }
                internStarRec_PAL_free(copy);
            }
        }
    }
    if (ret != 0) {
        GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}
