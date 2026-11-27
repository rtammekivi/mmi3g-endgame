/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

struct Phonebook_stateEvnt {
    struct Phonebook *c;
    int state;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
int PB_PhoneSimStateID(const char *ident, int *state) __asm__("FUN_0805c5a8");
void PB_GcfMsgMgr_Event_PhoneSimStateCB(void) __asm__("FUN_0805403c");

extern const char msg_noEvnt[] __asm__("s_0825cd10");
extern const char id_state[] __asm__("s_0825cd58");
extern const char msg_getIdentifierFailed[] __asm__("s_0825cd64");
extern const char msg_stateIdFailed[] __asm__("s_0825cdb8");
extern const char msg_mallocFailed[] __asm__("s_0825ce08");
extern const char msg_insertFailed[] __asm__("s_0825ce48");

int sPhonebook_PhoneSimState_EvntCB(struct Phonebook *c, void *ev) __asm__("FUN_0805e43c");

int sPhonebook_PhoneSimState_EvntCB(struct Phonebook *c, void *ev)
{
    int ret = 0;
    const char *ident = 0;
    int state = 0;
    struct Phonebook_stateEvnt *e;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, id_state, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_getIdentifierFailed);
    } else if (PB_PhoneSimStateID(ident, &state) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_stateIdFailed);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    } else {
        StarRec_PAL_memset(e, 0, sizeof(*e));
        e->c = c;
        e->state = state;
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, e, PB_GcfMsgMgr_Event_PhoneSimStateCB) != 0) {
            internStarRec_PAL_free(e);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
