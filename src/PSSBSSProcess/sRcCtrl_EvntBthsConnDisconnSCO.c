/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x1c - 4];
    void *msgMgr;
};

struct RcMsg {
    int type;
    char pad4[0x14 - 4];
    const char *name;
};

struct RcScoEvnt {
    struct RcCtrl *rc;
    int handle;
    int connected;
    void *profile;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sRcCtrl_ScoEvent(void) __asm__("FUN_0811c7fc");
int sRcCtrl_EvntBthsConnDisconnSCO(struct RcCtrl *rc, struct RcMsg *msg) __asm__("FUN_08103f58");

extern const char key_handle[] __asm__("s_082f20bc");
extern const char evt_connected[] __asm__("s_082f1344");
extern const char evt_disconnected[] __asm__("s_082f135c");
extern const char msg_scoInvalid[] __asm__("s_082f2e14");
extern const char msg_scoHandle[] __asm__("s_082f2e5c");
extern const char msg_scoMalloc[] __asm__("s_082f2eb4");
extern const char msg_scoEvent[] __asm__("s_082f2ef4");
extern const char msg_scoInsert[] __asm__("s_082f2f28");

int sRcCtrl_EvntBthsConnDisconnSCO(struct RcCtrl *rc, struct RcMsg *msg)
{
    int failed = 0;
    int *handle = 0;
    struct RcScoEvnt *ev;

    if (rc == 0) {
        failed = 1;
    } else if (msg == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_scoInvalid);
    } else if (GCFStruct_GetInteger(msg, key_handle, &handle) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_scoHandle);
    } else if ((ev = internStarRec_PAL_malloc(sizeof(*ev))) == 0) {
        CDispatcher_SendError2Router(rc->owner, msg_scoMalloc);
    } else {
        ev->rc = rc;
        ev->profile = (void *)4;
        ev->handle = *handle;
        if (StarRec_PAL_strcmp(evt_connected, msg->name) == 0) {
            ev->connected = 1;
        } else if (StarRec_PAL_strcmp(evt_disconnected, msg->name) == 0) {
            ev->connected = 0;
        } else {
            ev->connected = 0;
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_scoEvent);
        }
        if (GCFMsgMgr_InsertEvent(rc->msgMgr, ev, sRcCtrl_ScoEvent) != 0) {
            internStarRec_PAL_free(ev);
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_scoInsert);
        }
    }
    return failed;
}
