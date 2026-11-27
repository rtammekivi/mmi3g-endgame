/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct PhoneCtrl_evnt {
    int type;
    char pad4[0x14 - 4];
    const char *name;
};

struct PhoneCtrl_scoEvnt {
    struct PhoneCtrl *c;
    int handle;
    int connected;
    void *profile;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Event_ConDisconSCOCB(void) __asm__("FUN_081427a0");

extern const char str_handle[] __asm__("s_08343b9c");
extern const char evt_connected[] __asm__("s_0834323c");
extern const char evt_disconnected[] __asm__("s_08343254");
extern const char msg_noEvnt[] __asm__("s_083441d0");
extern const char msg_handle[] __asm__("s_08344214");
extern const char msg_mallocFailed[] __asm__("s_0834425c");
extern const char msg_badEvent[] __asm__("s_083442a8");
extern const char msg_insertFailed[] __asm__("s_083442d8");

int sPCtrl_EvntHfpConnDisconnSCO(struct PhoneCtrl *c, struct PhoneCtrl_evnt *msg) __asm__("FUN_0814a2b8");

int sPCtrl_EvntHfpConnDisconnSCO(struct PhoneCtrl *c, struct PhoneCtrl_evnt *msg)
{
    int failed = 0;
    int *handle = 0;
    struct PhoneCtrl_scoEvnt *ev;

    if (c == 0)
        failed = 1;
    else if (msg == 0) {
        failed = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(msg, str_handle, &handle) != 0)
        CDispatcher_SendError2Router(c->owner, msg_handle);
    else if ((ev = internStarRec_PAL_malloc(sizeof(*ev))) == 0)
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    else {
        StarRec_PAL_memset(ev, 0, sizeof(*ev));
        ev->c = c;
        ev->handle = *handle;
        ev->profile = (void *)1;
        if (StarRec_PAL_strcmp(evt_connected, msg->name) == 0)
            ev->connected = 1;
        else if (StarRec_PAL_strcmp(evt_disconnected, msg->name) == 0)
            ev->connected = 0;
        else {
            ev->connected = 0;
            CDispatcher_SendError2Router(c->owner, msg_badEvent);
        }
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, ev, PCtrl_GcfMsgMgr_Event_ConDisconSCOCB) != 0) {
            internStarRec_PAL_free(ev);
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return failed;
}
