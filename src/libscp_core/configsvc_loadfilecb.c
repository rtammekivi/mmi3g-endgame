#include "scp.h"

typedef struct LfSvc {
    void *disp;
    void *cfg;
} LfSvc;

typedef struct LfCall {
    int type;
} LfCall;

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetString(void *gcf, const char *name, const char **out);
int ConfigMgr_LoadFile(void *c, const char *file, const char *prefix);
int sConfigSvc_SendIdentFVResp(LfSvc *s, void *call, const char *ident, const char *value) __asm__("FUN_000107cc");
int sConfigSvc_LoadFile(LfSvc *s, LfCall *call) __asm__("FUN_000108c4");

const char errNone[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "CONFIG_ERROR_NONE";
static const char msgInvalid[] __attribute__((aligned(4))) = "ConfigSvc_LoadFile_Callback(): invalid message.";
static const char msgInvalidType[] __attribute__((aligned(4))) =
    "ConfigSvc_LoadFile_Callback(): invalid message type.";
const char keyFile[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "config_file";
static const char msgGetString[] __attribute__((aligned(4))) =
    "ConfigSvc_LoadFile_Callback(): GCFStruct_GetString() failed.";
const char modulePrefix[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "module_prefix";
const char errOpen[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "CONFIG_ERROR_OPEN_FILE";
static const char errRead[] __attribute__((aligned(4))) = "CONFIG_ERROR_READ_FILE";
const char errClose[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "CONFIG_ERROR_CLOSE_FILE";
const char errNotFound[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "CONFIG_ERROR_NOT_FOUND";
const char errDefault[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "CONFIG_ERROR_DEFAULT";
const char configError[] __attribute__((aligned(4))) __attribute__((visibility("hidden"))) = "config_error";
static const char msgIdentFV[] __attribute__((aligned(4))) =
    "ConfigSvc_LoadFile_Callback(): ConfigSvc_SendIdentFVResp() failed.";

int sConfigSvc_LoadFile(LfSvc *s, LfCall *call)
{
    int ret = 0;
    LfSvc *d = NULL;
    const char *file = NULL;
    const char *err = errNone;
    const char *prefix = NULL;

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
        }
        if (ret == 0) {
            switch (ConfigMgr_LoadFile(d->cfg, file, prefix)) {
            case 0:
                break;
            case 5:
                err = errOpen;
                break;
            case 6:
                err = errRead;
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
