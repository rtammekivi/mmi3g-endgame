#include "scp.h"

typedef struct SetCall {
    int messageType;
} SetCall;

typedef struct SetSvc {
    void *disp;
} SetSvc;

static const char msgInvalid[] __attribute__((aligned(4))) = "sSCFService_SetHeaderInfoCallback(): invalid message.";
static const char errKey[] __attribute__((aligned(4))) = "set_header_info_error";
const char scfError[] __asm__("d_0004a5e8") __attribute__((aligned(4), visibility("hidden"))) = "SCF_SERVICE_ERROR";
static const char msgFailed[] __attribute__((aligned(4))) =
    "sSCFService_SetHeaderInfoCallback(): sSCFService_SendGCFResp() failed.";

int CDispatcher_SendError2Router(void *d, const char *text);
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, int a) __asm__("FUN_000257c8");
int sSCFService_SetHeaderInfoCallback(SetSvc *s, SetCall *call) __asm__("FUN_00025984");

int sSCFService_SetHeaderInfoCallback(SetSvc *s, SetCall *call)
{
    int ret = 0;
    register SetSvc *c __asm__ ("r8");

    if (s == NULL) {
        ret = 1;
    } else if (c = s, call == NULL) {
        CDispatcher_SendError2Router(s->disp, msgInvalid);
        ret = 1;
    } else if (sSCFService_SendGCFResp(c, call, errKey, scfError, 0) != 0) {
        CDispatcher_SendError2Router(c->disp, msgFailed);
        ret = 1;
    }
    return ret;
}
