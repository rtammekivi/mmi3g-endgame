/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad4[12];
    void *gcfMsgMgr;
};

struct GcfEvnt {
    char pad0[24];
    void *fields;
};

struct DD_suppServiceData {
    struct DeviceData *m;
    int value;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, void **node) __asm__("FUN_08047660");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
void DD_GcfMsgMgr_Event_SuppServiceCB(void *pCtx, int cmd) __asm__("FUN_0807d03c");

extern const char msg_noEvnt[] __asm__("s_082a163c");
extern const char key_state[] __asm__("s_082a1688");
extern const char msg_stateFailed[] __asm__("s_082a1690");
extern const char key_action[] __asm__("s_082a16f0");
extern const char msg_actionFailed[] __asm__("s_082a16f8");
extern const char msg_mallocFailed[] __asm__("s_082a1758");
extern const char msg_insertFailed[] __asm__("s_082a17ac");

int sDeviceData_PhoneSuppService_EvntCB(struct DeviceData *c, struct GcfEvnt *ev) __asm__("FUN_0808d630");

int sDeviceData_PhoneSuppService_EvntCB(struct DeviceData *c, struct GcfEvnt *ev)
{
    struct DD_suppServiceData *e = 0;
    int ret = 0;
    void *state = 0;
    void *action = 0;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else {
        if (GCFStruct_GetNextFV4Name(ev->fields, key_state, &state) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_stateFailed);
        } else if (GCFStruct_GetNextFV4Name(ev->fields, key_action, &action) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_actionFailed);
        } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(e, 0, sizeof(*e));
            e->m = c;
            e->value = 1;
        }
        if (ret == 0) {
            if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, e, DD_GcfMsgMgr_Event_SuppServiceCB) != 0) {
                internStarRec_PAL_free(e);
                ret = 1;
                CDispatcher_SendError2Router(c->owner, msg_insertFailed);
            }
        } else
            internStarRec_PAL_free(e);
    }
    return ret;
}
