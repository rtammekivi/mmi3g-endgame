/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *eventMgr;
};

struct MCtrl_inst {
    int f0;
    char mediaName[0x174 - 4];
    int service;
    char pad178[0x18c - 0x178];
    char addr[0x1a0 - 0x18c];
};

struct MediaConnected_evt {
    struct MCtrl *m;
    char *mediaName;
    char *address;
    int service;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int MCtrl_GetServiceTypeString(int type, const char **out) __asm__("FUN_081fb9b0");
int sMCtrl_MediaConnected_eventDataComposeFunc(void *gcf, struct MediaConnected_evt *evt) __asm__("FUN_0822e0f8");
int MCtrl_MediaConnected_Event(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822e06c");

extern const char msg_badInst[] __asm__("s_08397c3c");
extern const char str_mediaConnected[] __asm__("s_08397c7c");
extern const char msg_sendFailed[] __asm__("s_08397c98");
extern const char id_media_name[] __asm__("s_08397cdc");
extern const char msg_mediaNameFailed[] __asm__("s_08397ce8");
extern const char id_address[] __asm__("s_08397d54");
extern const char msg_addressFailed[] __asm__("s_08397d5c");
extern const char msg_serviceTypeFailed[] __asm__("s_08397dc4");
extern const char id_service[] __asm__("s_08397e18");
extern const char msg_serviceFailed[] __asm__("s_08397e20");

int MCtrl_MediaConnected_Event(struct MCtrl *m, struct MCtrl_inst *inst)
{
    int ret = 0;
    struct MediaConnected_evt evt;
    int r;

    if (m == 0)
        ret = 1;
    else if (inst == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badInst);
    } else {
        evt.m = m;
        evt.mediaName = inst->mediaName;
        evt.address = inst->addr;
        evt.service = inst->service;
        r = EventMgr_Send(m->eventMgr, str_mediaConnected, &evt, sMCtrl_MediaConnected_eventDataComposeFunc);
        if (r != 0 && r != 3) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}

int sMCtrl_MediaConnected_eventDataComposeFunc(void *gcf, struct MediaConnected_evt *evt)
{
    int ret = 0;
    const char *service = 0;

    if (gcf == 0)
        ret = 2;
    else if (evt == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_media_name, evt->mediaName) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(evt->m->owner, msg_mediaNameFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_address, evt->address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(evt->m->owner, msg_addressFailed);
    } else if (MCtrl_GetServiceTypeString(evt->service, &service) == 1)
        CDispatcher_SendError2Router(evt->m->owner, msg_serviceTypeFailed);
    else if (GCFStruct_AppendStringFV(gcf, id_service, service) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(evt->m->owner, msg_serviceFailed);
    }
    return ret;
}
