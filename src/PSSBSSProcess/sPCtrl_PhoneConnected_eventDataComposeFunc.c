/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl {
    void *owner;
};

struct PhoneConnected_evt {
    struct PCtrl *p;
    char *name;
    char *address;
    int service;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int PCtrl_GetServiceTypeString(int type, const char **out) __asm__("FUN_08149684");
int sPCtrl_PhoneConnected_eventDataComposeFunc(void *gcf, struct PhoneConnected_evt *evt) __asm__("FUN_08146ae4");

extern const char id_phone_name[] __asm__("s_0833e26c");
extern const char msg_phoneNameFailed[] __asm__("s_0833e278");
extern const char id_address[] __asm__("s_0833aed8");
extern const char msg_addressFailed[] __asm__("s_0833e2e4");
extern const char msg_serviceTypeFailed[] __asm__("s_0833e34c");
extern const char id_service[] __asm__("s_0833e3a0");
extern const char msg_serviceFailed[] __asm__("s_0833e3a8");

int sPCtrl_PhoneConnected_eventDataComposeFunc(void *gcf, struct PhoneConnected_evt *evt)
{
    int ret = 0;
    const char *service = 0;

    if (gcf == 0)
        ret = 2;
    else if (evt == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_phone_name, evt->name) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(evt->p->owner, msg_phoneNameFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_address, evt->address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(evt->p->owner, msg_addressFailed);
    } else if (PCtrl_GetServiceTypeString(evt->service, &service) == 1)
        CDispatcher_SendError2Router(evt->p->owner, msg_serviceTypeFailed);
    else if (GCFStruct_AppendStringFV(gcf, id_service, service) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(evt->p->owner, msg_serviceFailed);
    }
    return ret;
}
