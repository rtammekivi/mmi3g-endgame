/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
    char pad10[12];
    void *shm;
};

struct DeviceData_stateEvnt {
    struct DeviceData *c;
    int state;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int SharedMemAccess_Set(void *shm, int *value) __asm__("FUN_0805c884");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
int DD_PhoneSimStateID(const char *ident, int *state) __asm__("FUN_08089bfc");
void DD_GcfMsgMgr_Event_PhoneSimStateCB(void) __asm__("FUN_0807c324");

extern const char msg_noEvnt[] __asm__("s_0829db8c");
extern const char id_state[] __asm__("s_0829dbd4");
extern const char msg_getIdentifierFailed[] __asm__("s_0829dbe0");
extern const char msg_stateIdFailed[] __asm__("s_0829dc34");
extern const char msg_mallocFailed[] __asm__("s_0829dc84");
extern const char msg_setFailed[] __asm__("s_0829dcc8");
extern const char msg_insertFailed[] __asm__("s_0829dd30");

int sDeviceData_PhoneSimState_EvntCB(void *arg, void *ev) __asm__("FUN_0808b518");

int sDeviceData_PhoneSimState_EvntCB(void *arg, void *ev)
{
    struct DeviceData *c = arg;
    int ret = 0;
    const char *ident = 0;
    int state = 0;
    struct DeviceData_stateEvnt *e;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, id_state, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_getIdentifierFailed);
    } else if (DD_PhoneSimStateID(ident, &state) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_stateIdFailed);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    } else {
        if (state != 3) {
            int mode = 1;
            if (SharedMemAccess_Set(c->shm, &mode) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(c->owner, msg_setFailed);
            }
        }
        if (ret == 0) {
            StarRec_PAL_memset(e, 0, sizeof(*e));
            e->c = c;
            e->state = state;
            if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, e, DD_GcfMsgMgr_Event_PhoneSimStateCB) != 0) {
                internStarRec_PAL_free(e);
                ret = 1;
                CDispatcher_SendError2Router(c->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
