/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
};

struct SMS_receivedEvnt {
    struct SMS *m;
    int storage;
    int index;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
int PhoneSmsStorage_fromStr(const char *s, int *out) __asm__("FUN_08097a9c");
void SMS_GcfMsgMgr_Event_PhoneSMSReceivedCB(void *pCtx, int cmd) __asm__("FUN_08091928");

extern const char msg_noEvnt[] __asm__("s_082b1ebc");
extern const char key_index[] __asm__("s_082b1f00");
extern const char msg_getIntegerFailed[] __asm__("s_082b1f08");
extern const char key_storage[] __asm__("s_082b1f54");
extern const char msg_getIdentifierFailed[] __asm__("s_082b1f5c");
extern const char msg_storageIdFailed[] __asm__("s_082b1fac");
extern const char msg_mallocFailed[] __asm__("s_082b1ff8");
extern const char msg_insertFailed[] __asm__("s_082b2038");

int sSMS_PhoneSMSReceived_EvntCB(struct SMS *m, void *ev) __asm__("FUN_08099d60");

int sSMS_PhoneSMSReceived_EvntCB(struct SMS *m, void *ev)
{
    int ret = 0;
    const char *ident = 0;
    int storage = 0;
    int *index = 0;
    struct SMS_receivedEvnt *e;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, key_index, &index) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_getIntegerFailed);
    } else if (GCFStruct_GetIdentifier(ev, key_storage, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_getIdentifierFailed);
    } else if (PhoneSmsStorage_fromStr(ident, &storage) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_storageIdFailed);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
    } else {
        StarRec_PAL_memset(e, 0, sizeof(*e));
        e->storage = storage;
        e->m = m;
        e->index = *index;
        if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, e, SMS_GcfMsgMgr_Event_PhoneSMSReceivedCB) != 0) {
            internStarRec_PAL_free(e);
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_insertFailed);
        }
    }
    return ret;
}
