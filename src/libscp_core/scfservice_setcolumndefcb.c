#include "scp.h"

typedef struct SetCall {
    int messageType;
} SetCall;

typedef struct SetSvc {
    void *disp;
} SetSvc;

extern const char scfError[] __asm__("d_0004a5e8") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int sSCFService_SendGCFResp(SetSvc *s, SetCall *call, const char *key, const char *value, int a) __asm__("FUN_000257c8");
int sSCFService_SetColumnDefinitionCallback(SetSvc *s, SetCall *call) __asm__("FUN_00026688");

int sSCFService_SetColumnDefinitionCallback(SetSvc *s, SetCall *call)
{
    int ret = 0;
    register SetSvc *c __asm__ ("r8");

    if (s == NULL) {
        ret = 1;
    } else if (c = s, call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_SetColumnDefinitionCallback(): invalid message.");
        ret = 1;
    } else if (sSCFService_SendGCFResp(c, call, "set_column_definition_error", scfError, 0) != 0) {
        CDispatcher_SendError2Router(c->disp,
                                     "sSCFService_SetColumnDefinitionCallback(): sSCFService_SendGCFResp() failed.");
        ret = 1;
    }
    return ret;
}
