/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
};

struct SMS_deliverEvnt {
    struct SMS *m;
    char name[64];
    int status;
    char pdu[400];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
int PhoneSmsstatus_fromStr(const char *s, int *out) __asm__("FUN_080979f4");
void SMS_GcfMsgMgr_Event_PhoneSMSDeliverCB(void *pCtx, int cmd) __asm__("FUN_08093084");

extern const char msg_noEvnt[] __asm__("s_082b32f4");
extern const char key_name[] __asm__("s_082b3338");
extern const char msg_getIntegerFailed[] __asm__("s_082b3340");
extern const char key_status[] __asm__("s_082b338c");
extern const char msg_getIdentifierFailed[] __asm__("s_082b3394");
extern const char key_pdu[] __asm__("d_082b33e2+2");
extern const char msg_getStringFailed[] __asm__("s_082b33e8");
extern const char msg_statusIdFailed[] __asm__("s_082b3434");
extern const char msg_mallocFailed[] __asm__("s_082b3478");
extern const char msg_insertFailed[] __asm__("s_082b34b4");

int sSMS_PhoneSMSDeliver_EvntCB(struct SMS *m, void *ev) __asm__("FUN_0809aa68");

int sSMS_PhoneSMSDeliver_EvntCB(struct SMS *m, void *ev)
{
    int ret = 0;
    char *name = 0;
    const char *ident = 0;
    char *pdu = 0;
    int status;
    struct SMS_deliverEvnt *e;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetString(ev, key_name, &name) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_getIntegerFailed);
    } else if (GCFStruct_GetIdentifier(ev, key_status, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_getIdentifierFailed);
    } else if (GCFStruct_GetString(ev, key_pdu, &pdu) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_getStringFailed);
    } else if (PhoneSmsstatus_fromStr(ident, &status) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_statusIdFailed);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
    } else {
        StarRec_PAL_memset(e, 0, sizeof(*e));
        e->m = m;
        StarRec_PAL_strncpy(e->name, name, sizeof(e->name));
        e->name[sizeof(e->name) - 1] = 0;
        e->status = status;
        StarRec_PAL_strncpy(e->pdu, pdu, sizeof(e->pdu));
        e->pdu[sizeof(e->pdu) - 1] = 0;
        if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, e, SMS_GcfMsgMgr_Event_PhoneSMSDeliverCB) != 0) {
            internStarRec_PAL_free(e);
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_insertFailed);
        }
    }
    return ret;
}
