/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
};

struct DeviceData_simSvcEvnt {
    struct DeviceData *c;
    int state;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void DD_GcfMsgMgr_Event_SimServiceEventCB(void) __asm__("FUN_0807df6c");

extern const char msg_noEvnt[] __asm__("s_082a1a30");
extern const char msg_mallocFailed[] __asm__("s_082a1a80");
extern const char msg_insertFailed[] __asm__("s_082a1ad4");

int sDeviceData_SimServiceConnected_EvntCB(struct DeviceData *c, void *ev) __asm__("FUN_0808d88c");

int sDeviceData_SimServiceConnected_EvntCB(struct DeviceData *c, void *ev)
{
    int ret = 0;
    struct DeviceData_simSvcEvnt *e;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    } else {
        StarRec_PAL_memset(e, 0, sizeof(*e));
        e->c = c;
        e->state = 0;
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, e, DD_GcfMsgMgr_Event_SimServiceEventCB) != 0) {
            internStarRec_PAL_free(e);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
