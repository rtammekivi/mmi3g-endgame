#include "scp.h"

typedef struct SfSvc {
    void *disp;
    void *cfg;
} SfSvc;

typedef struct SfCall {
    int type;
} SfCall;

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetString(void *gcf, const char *name, const char **out);
int ConfigMgr_StoreFile(void *c, const char *file, const char *prefix, const char *key);
int sConfigSvc_SendIdentFVResp(SfSvc *s, void *call, const char *ident, const char *value) __asm__("FUN_000107cc");
int sConfigSvc_StoreFile(SfSvc *s, SfCall *call) __asm__("FUN_00010a3c");

extern const char errNone[] __attribute__((visibility("hidden")));
extern const char keyFile[] __attribute__((visibility("hidden")));
extern const char modulePrefix[] __attribute__((visibility("hidden")));
extern const char errOpen[] __attribute__((visibility("hidden")));
extern const char errClose[] __attribute__((visibility("hidden")));
extern const char errNotFound[] __attribute__((visibility("hidden")));
extern const char errDefault[] __attribute__((visibility("hidden")));
extern const char configError[] __attribute__((visibility("hidden")));

static const char msgInvalid[] __attribute__((aligned(4))) = "ConfigSvc_StoreFile_Callback(): invalid message.";
static const char msgInvalidType[] __attribute__((aligned(4))) =
    "ConfigSvc_StoreFile_Callback(): invalid message type.";
static const char msgGetString[] __attribute__((aligned(4))) =
    "ConfigSvc_StoreFile_Callback(): GCFStruct_GetString() failed.";
const char keyName[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "key_name";
static const char errWrite[] __attribute__((aligned(4))) = "CONFIG_ERROR_WRITE_FILE";
static const char msgIdentFV[] __attribute__((aligned(4))) =
    "ConfigSvc_StoreFile_Callback(): ConfigSvc_SendIdentFVResp() failed.";

int sConfigSvc_StoreFile(SfSvc *s, SfCall *call)
{
    int ret = 0;
    SfSvc *d = NULL;
    const char *file = NULL;
    const char *err = errNone;
    const char *prefix = NULL;
    const char *key = NULL;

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
        if (GCFStruct_GetString(call, keyFile, &file) != 0) {
            CDispatcher_SendError2Router(d->disp, msgGetString);
            ret = 1;
        } else if (GCFStruct_GetString(call, modulePrefix, &prefix) != 0) {
            CDispatcher_SendError2Router(d->disp, msgGetString);
            ret = 1;
        } else if (GCFStruct_GetString(call, keyName, &key) != 0) {
            CDispatcher_SendError2Router(d->disp, msgGetString);
            ret = 1;
        }
        if (ret == 0) {
            switch (ConfigMgr_StoreFile(d->cfg, file, prefix, key)) {
            case 0:
                break;
            case 5:
                err = errOpen;
                break;
            case 7:
                err = errWrite;
                break;
            case 8:
                err = errClose;
                break;
            case 9:
                err = errNotFound;
                break;
            default:
                err = errDefault;
                break;
            }
            if (sConfigSvc_SendIdentFVResp(d, call, configError, err) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(d->disp, msgIdentFV);
            }
        }
    }
    return ret;
}
