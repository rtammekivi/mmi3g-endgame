/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *eventMgr;
};

struct MCtrl_inst {
    int f0;
    char mediaName[0x174 - 4];
    int f174;
    char pad178[0x18c - 0x178];
    char addr[0x1a0 - 0x18c];
};

struct MediaDisconnected_evt {
    struct MCtrl *m;
    char *mediaName;
    char *address;
    int service;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sMCtrl_MediaDisconnected_eventDataComposeFunc(void *gcf, struct MediaDisconnected_evt *evt) __asm__("FUN_0822e238");
int MCtrl_MediaDisconnected_Event(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822e1b4");

extern const char msg_badInst[] __asm__("s_08397e88");
extern const char str_mediaDisconnected[] __asm__("s_08397ec8");
extern const char msg_sendFailed[] __asm__("s_08397ee8");
extern const char id_media_name[] __asm__("s_08397cdc");
extern const char msg_mediaNameFailed[] __asm__("s_08397f30");

int MCtrl_MediaDisconnected_Event(struct MCtrl *m, struct MCtrl_inst *inst)
{
    int ret = 0;
    struct MediaDisconnected_evt evt;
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
        r = EventMgr_Send(m->eventMgr, str_mediaDisconnected, &evt, sMCtrl_MediaDisconnected_eventDataComposeFunc);
        if (r != 0 && r != 3) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}

int sMCtrl_MediaDisconnected_eventDataComposeFunc(void *gcf, struct MediaDisconnected_evt *evt)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (evt == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_media_name, evt->mediaName) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(evt->m->owner, msg_mediaNameFailed);
    }
    return ret;
}
