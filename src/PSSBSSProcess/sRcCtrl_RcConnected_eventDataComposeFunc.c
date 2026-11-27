/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
};

struct RcConnected_evt {
    struct RcCtrl *rc;
    char *name;
    char *address;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sRcCtrl_RcConnected_eventDataComposeFunc(void *gcf, struct RcConnected_evt *evt) __asm__("FUN_0811fd08");

extern const char id_remotectrl_name[] __asm__("s_0830d07c");
extern const char msg_nameFailed[] __asm__("s_0830d08c");
extern const char id_address[] __asm__("s_0830a854");
extern const char msg_addressFailed[] __asm__("s_0830d0fc");

int sRcCtrl_RcConnected_eventDataComposeFunc(void *gcf, struct RcConnected_evt *evt)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (evt == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_remotectrl_name, evt->name) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(evt->rc->owner, msg_nameFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_address, evt->address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(evt->rc->owner, msg_addressFailed);
    }
    return ret;
}
