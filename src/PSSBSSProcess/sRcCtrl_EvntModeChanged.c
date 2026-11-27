/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x1c - 4];
    void *msgMgr;
};

struct RcModeEvnt {
    struct RcCtrl *rc;
    char mode[64];
    int handle;
    int which;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sRcCtrl_ModeChangedEvent(void) __asm__("FUN_0811bc68");
int sRcCtrl_EvntModeChanged(struct RcCtrl *rc, void *gcf, int which) __asm__("FUN_08104054");

extern const char key_handle[] __asm__("s_082f20bc");
extern const char key_mode[] __asm__("s_082f19d4");
extern const char msg_emcInvalid[] __asm__("s_082f2f6c");
extern const char msg_emcHandle[] __asm__("s_082f2fac");
extern const char msg_emcMode[] __asm__("s_082f2ffc");
extern const char msg_emcMalloc[] __asm__("s_082f3048");
extern const char msg_emcInsert[] __asm__("s_082f3080");

int sRcCtrl_EvntModeChanged(struct RcCtrl *rc, void *gcf, int which)
{
    int failed = 0;
    int *handle = 0;
    const char *mode = 0;
    struct RcModeEvnt *ev;

    if (rc == 0) {
        failed = 1;
    } else if (gcf == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_emcInvalid);
    } else if (GCFStruct_GetInteger(gcf, key_handle, &handle) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_emcHandle);
    } else if (GCFStruct_GetString(gcf, key_mode, &mode) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_emcMode);
    } else if ((ev = internStarRec_PAL_malloc(sizeof(*ev))) == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_emcMalloc);
    } else {
        ev->rc = rc;
        ev->handle = *handle;
        ev->which = which;
        StarRec_PAL_memset(ev->mode, 0, sizeof(ev->mode));
        StarRec_PAL_strncpy(ev->mode, mode, sizeof(ev->mode) - 1);
        if (GCFMsgMgr_InsertEvent(rc->msgMgr, ev, sRcCtrl_ModeChangedEvent) != 0) {
            internStarRec_PAL_free(ev);
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_emcInsert);
        }
    }
    return failed;
}
