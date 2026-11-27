/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

struct SMS_stateEvnt {
    struct SMS *c;
    int state;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
int SMS_PhoneSimStateID(const char *ident, int *state) __asm__("FUN_08097b28");
void SMS_GcfMsgMgr_Event_PhoneSimStateCB(void) __asm__("FUN_08092b94");

extern const char msg_noEvnt[] __asm__("s_082b1bf4");
extern const char id_state[] __asm__("s_082b1c38");
extern const char msg_getIdentifierFailed[] __asm__("s_082b1c44");
extern const char msg_stateIdFailed[] __asm__("s_082b1c90");
extern const char msg_mallocFailed[] __asm__("s_082b1cd8");
extern const char msg_insertFailed[] __asm__("s_082b1d14");

int sSMS_PhoneSimState_EvntCB(struct SMS *c, void *ev) __asm__("FUN_08099b98");

int sSMS_PhoneSimState_EvntCB(struct SMS *c, void *ev)
{
    int ret = 0;
    const char *ident = 0;
    int state = 0;
    struct SMS_stateEvnt *e;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, id_state, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_getIdentifierFailed);
    } else if (SMS_PhoneSimStateID(ident, &state) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_stateIdFailed);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    } else {
        StarRec_PAL_memset(e, 0, sizeof(*e));
        e->c = c;
        e->state = state;
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, e, SMS_GcfMsgMgr_Event_PhoneSimStateCB) != 0) {
            internStarRec_PAL_free(e);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
