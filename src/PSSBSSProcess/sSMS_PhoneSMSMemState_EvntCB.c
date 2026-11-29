/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
};

struct SMS_memStateEvnt {
    struct SMS *m;
    int state;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
int PhoneSmsMemstate_fromStr(const char *s, int *out) __asm__("FUN_08097bec");
void SMS_GcfMsgMgr_Event_PhoneSMSMemStateCB(void *pEvent, int type) __asm__("FUN_08094e8c");

extern const char msg_noEvnt[] __asm__("s_082b36a8");
extern const char key_state[] __asm__("s_082b36ec");
extern const char msg_getIdentifierFailed[] __asm__("s_082b36f4");
extern const char msg_mallocFailed[] __asm__("s_082b374c");
extern const char msg_stateIdFailed[] __asm__("s_082b378c");
extern const char msg_insertFailed[] __asm__("s_082b37cc");

int sSMS_PhoneSMSMemState_EvntCB(struct SMS *m, void *ev) __asm__("FUN_0809acf4");

int sSMS_PhoneSMSMemState_EvntCB(struct SMS *m, void *ev)
{
    int ret = 0;
    const char *ident;
    struct SMS_memStateEvnt *e;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (ident = 0, GCFStruct_GetIdentifier(ev, key_state, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_getIdentifierFailed);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
    } else if (PhoneSmsMemstate_fromStr(ident, &e->state) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_stateIdFailed);
    } else {
        e->m = m;
        if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, e, SMS_GcfMsgMgr_Event_PhoneSMSMemStateCB) != 0) {
            internStarRec_PAL_free(e);
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_insertFailed);
        }
    }
    return ret;
}
