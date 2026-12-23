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
int GCFStruct_CreateRespHeader(void *call, void **gcf);
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value);
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value);
int GCFStruct_FreeGCFStruct(void *gcf);
int ConfigMgr_GetKeyElem(void *c, const char *section, int index, const char **value, int *len);
int GCFStruct_GetString(void *gcf, const char *name, const char **out);
int dynstring_init(char ***ds);
int dynstring_deInit(char ***ds);
int dynstring_append(char **ds, const char *format, ...);
int sConfigSvc_GetKeyList(CsvSvc *s, CsvCall *call) __asm__("FUN_0001123c");

extern const char modulePrefix[] __attribute__((visibility("hidden")));
extern const char listSeparator[] __attribute__((visibility("hidden")));
extern const char listFormat[] __attribute__((visibility("hidden")));
extern const char errNone[] __attribute__((visibility("hidden")));
extern const char errNotFound[] __attribute__((visibility("hidden")));
extern const char errDefault[] __attribute__((visibility("hidden")));
extern const char configError[] __attribute__((visibility("hidden")));

int sConfigSvc_GetKeyList(CsvSvc *s, CsvCall *call)
{
    int ret = 0;
    int rc = 0;
    CsvSvc *d = NULL;
    const char *err = errNone;
    const char *key = NULL;
    void *resp = NULL;
    int idx = 0;
    char **ds = NULL;
    const char *text = NULL;
    int len = 0;
    char *copy;

    if (s == NULL) {
        ret = 1;
    } else {
        d = s;
        if (call == NULL) {
            CDispatcher_SendError2Router(d->disp, "ConfigSvc_GetKeyList_Callback(): invalid message.");
            ret = 1;
        } else if (call->type != 1) {
            CDispatcher_SendError2Router(d->disp, "ConfigSvc_GetKeyList_Callback(): invalid message type.");
            ret = 1;
        }
    }
    if (ret == 0) {
        if (GCFStruct_GetString(call, modulePrefix, &key) != 0) {
            CDispatcher_SendError2Router(d->disp, "ConfigSvc_GetKeyList_Callback(): GCFStruct_GetString() failed.");
            ret = 1;
        } else if (dynstring_init(&ds) != 0) {
            CDispatcher_SendError2Router(d->disp, "ConfigSvc_GetKeyList_Callback(): dynstring_init() failed.");
            ret = 1;
        } else {
            while ((rc != 9) & !ret) {
                rc = ConfigMgr_GetKeyElem(d->cfg, key, idx, &text, &len);
                switch (rc) {
                case 0:
                    copy = internStarRec_PAL_calloc(len + 1, 1);
                    if (copy == NULL) {
                        CDispatcher_SendError2Router(d->disp, "ConfigSvc_GetKeyList_Callback(): no memory available.");
                        ret = 1;
                    } else {
                        StarRec_PAL_strncpy(copy, text, len);
                        if (idx != 0 && dynstring_append(ds, listSeparator) != 0) {
                            CDispatcher_SendError2Router(d->disp, "ConfigSvc_GetKeyList_Callback(): dynstring_append() failed.");
                            ret = 1;
                        } else {
                            if (dynstring_append(ds, listFormat, copy) != 0) {
                                CDispatcher_SendError2Router(d->disp, "ConfigSvc_GetKeyList_Callback(): dynstring_append() failed.");
                                ret = 1;
                            }
                            internStarRec_PAL_free(copy);
                        }
                    }
                    break;
                case 9:
                    if (idx == 0) {
                        err = errNotFound;
                    }
                    break;
                default:
                    err = errDefault;
                    break;
                }
                idx++;
            }
        }
        if (ret == 0) {
            if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
                CDispatcher_SendError2Router(d->disp, "ConfigSvc_GetKeyList_Callback(): GCFStruct_CreateRespHeader() failed.");
                ret = 1;
            } else if (GCFStruct_AppendStringFV(resp, "key_name_list", *ds) != 0) {
                CDispatcher_SendError2Router(d->disp, "ConfigSvc_GetKeyList_Callback(): GCFStruct_AppendStringFV() failed.");
                ret = 1;
            } else if (GCFStruct_AppendIdentFV(resp, configError, err) != 0) {
                CDispatcher_SendError2Router(d->disp, "ConfigSvc_GetKeyList_Callback(): GCFStruct_AppendIdentFV() failed.");
                ret = 1;
            } else if (CDispatcher_SendGCFStruct2Router(d->disp, resp) != 0) {
                CDispatcher_SendError2Router(d->disp, "ConfigSvc_GetKeyList_Callback(): CDispatcher_SendGCFStruct2Router() failed.");
                ret = 1;
            }
        }
    }
    if (ret != 0) {
        if (ds != NULL) {
            dynstring_deInit(&ds);
        }
        if (resp != NULL) {
            GCFStruct_FreeGCFStruct(resp);
        }
    }
    return ret;
}
