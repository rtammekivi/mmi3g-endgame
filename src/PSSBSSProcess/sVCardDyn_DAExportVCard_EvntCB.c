/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[28 - 0x04];
    void *msgQueue;
    char pad20[40 - 32];
    unsigned int flags;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int BssOppclient_fromStr(const char *s, int *out) __asm__("FUN_080a0970");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int MsgQueue_TrySendMsg(void *q, void *msg, int flags) __asm__("FUN_08048c78");

extern const char msg_noEvnt[] __asm__("s_082bf850");
extern const char msg_notOpen[] __asm__("s_082bf898");
extern const char key_result[] __asm__("s_082bd3d4");
extern const char msg_result[] __asm__("s_082bf8f8");
extern const char msg_resultId[] __asm__("s_082bf950");
extern const char msg_mallocFailed[] __asm__("s_082bf9a8");
extern const char msg_sendFailed[] __asm__("s_082bf9f8");

int sVCardDyn_DAExportVCard_EvntCB(struct VCard *vc, void *ev) __asm__("FUN_080a2150");

int sVCardDyn_DAExportVCard_EvntCB(struct VCard *vc, void *ev)
{
    int ret = 0;
    const char *str = 0;
    int result = 0;
    int *msg;

    if (vc == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_noEvnt);
    } else if (!(vc->flags & 1))
        CDispatcher_SendInfo2Router(vc->owner, msg_notOpen);
    else if (GCFStruct_GetIdentifier(ev, key_result, &str) != 0)
        CDispatcher_SendError2Router(vc->owner, msg_result);
    else if (BssOppclient_fromStr(str, &result) == 1)
        CDispatcher_SendError2Router(vc->owner, msg_resultId);
    else if ((msg = internStarRec_PAL_malloc(sizeof(*msg))) == 0)
        CDispatcher_SendError2Router(vc->owner, msg_mallocFailed);
    else {
        StarRec_PAL_memset(msg, 0, sizeof(*msg));
        *msg = result;
        if (MsgQueue_TrySendMsg(vc->msgQueue, msg, 0) != 0)
            CDispatcher_SendError2Router(vc->owner, msg_sendFailed);
    }
    return ret;
}
