#include "scp.h"

typedef struct CsvSvc {
    void *disp;
    void *cfg;
} CsvSvc;

typedef struct CsvCall {
    int type;
} CsvCall;

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetString(void *gcf, const char *name, const char **out);
int ConfigMgr_SetValueString(void *c, const char *section, const char *key, const char *value);
int sConfigSvc_SendIdentFVResp(CsvSvc *s, void *call, const char *ident, const char *value) __asm__("FUN_000107cc");
int sConfigSvc_SetValue(CsvSvc *s, CsvCall *call) __asm__("FUN_00010e28");

extern const char errNone[] __asm__("d_00040b38") __attribute__((visibility("hidden")));
extern const char modulePrefix[] __asm__("d_00040c00") __attribute__((visibility("hidden")));
extern const char errDefault[] __asm__("d_00040c70") __attribute__((visibility("hidden")));
extern const char configError[] __asm__("d_00040c88") __attribute__((visibility("hidden")));
extern const char keyName[] __asm__("d_00040d88") __attribute__((visibility("hidden")));
extern const char keyValue[] __asm__("d_00040f30") __attribute__((visibility("hidden")));

int sConfigSvc_SetValue(CsvSvc *s, CsvCall *call)
{
    int ret = 0;
    CsvSvc *d = NULL;
    const char *key = NULL;
    const char *err = errNone;
    const char *name = NULL;
    const char *value = NULL;

    if (s == NULL) {
        ret = 1;
    } else {
        d = s;
        if (call == NULL) {
            CDispatcher_SendError2Router(d->disp, "ConfigSvc_SetValueString_Callback(): invalid message.");
            ret = 1;
        } else if (call->type != 1) {
            CDispatcher_SendError2Router(d->disp, "ConfigSvc_SetValueString_Callback(): invalid message type.");
            ret = 1;
        }
    }
    if (ret == 0) {
        if (GCFStruct_GetString(call, modulePrefix, &key) != 0) {
            CDispatcher_SendError2Router(d->disp, "ConfigSvc_SetValueString_Callback(): GCFStruct_GetString() failed.");
            ret = 1;
        } else if (GCFStruct_GetString(call, keyName, &name) != 0) {
            CDispatcher_SendError2Router(d->disp, "ConfigSvc_SetValueString_Callback(): GCFStruct_GetString() failed.");
            ret = 1;
        } else if (GCFStruct_GetString(call, keyValue, &value) != 0) {
            CDispatcher_SendError2Router(d->disp, "ConfigSvc_SetValueString_Callback(): GCFStruct_GetString() failed.");
            ret = 1;
        }
        if (ret == 0) {
            if (ConfigMgr_SetValueString(d->cfg, key, name, value) != 0) {
                err = errDefault;
            }
            if (sConfigSvc_SendIdentFVResp(d, call, configError, err) != 0) {
                CDispatcher_SendError2Router(d->disp,
                                             "ConfigSvc_SetValueString_Callback(): ConfigSvc_SendIdentFVResp() failed.");
                ret = 1;
            }
        }
    }
    return ret;
}
