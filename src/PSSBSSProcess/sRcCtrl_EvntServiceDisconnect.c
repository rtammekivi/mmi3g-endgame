/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x1c - 4];
    void *msgMgr;
};

struct RcDisconnectEvnt {
    struct RcCtrl *rc;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sRcCtrl_ServiceDisconnectEvent(void) __asm__("FUN_0811bb2c");
int sRcCtrl_EvntServiceDisconnect(struct RcCtrl *rc, void *gcf) __asm__("FUN_081035d8");

extern const char key_handle[] __asm__("s_082f20bc");
extern const char msg_esdInvalid[] __asm__("s_082f2194");
extern const char msg_esdHandle[] __asm__("s_082f21dc");
extern const char msg_esdMalloc[] __asm__("s_082f2234");
extern const char msg_esdInsert[] __asm__("s_082f2274");

int sRcCtrl_EvntServiceDisconnect(struct RcCtrl *rc, void *gcf)
{
    int failed = 0;
    int *handle = 0;
    struct RcDisconnectEvnt *ev;

    if (rc == 0) {
        failed = 1;
    } else if (gcf == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_esdInvalid);
    } else if (GCFStruct_GetInteger(gcf, key_handle, &handle) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_esdHandle);
    } else if ((ev = internStarRec_PAL_malloc(sizeof(*ev))) == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_esdMalloc);
    } else {
        ev->rc = rc;
        ev->handle = *handle;
        if (GCFMsgMgr_InsertEvent(rc->msgMgr, ev, sRcCtrl_ServiceDisconnectEvent) != 0) {
            internStarRec_PAL_free(ev);
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_esdInsert);
        }
    }
    return failed;
}
