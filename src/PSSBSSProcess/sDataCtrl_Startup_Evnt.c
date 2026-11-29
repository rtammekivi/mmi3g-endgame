/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataCtrl {
    void *owner;
    char pad04[0x4c - 0x04];
    void *gcfMsgMgr;
};

struct DataCtrl_startupEvnt {
    struct DataCtrl *c;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
void DCtrl_GcfMsgMgr_Event_StartupCB(void *pEvt, int cmd) __asm__("FUN_080b5710");

extern const char msg_noEvnt[] __asm__("s_08262464");
extern const char msg_mallocFailed[] __asm__("s_082624a4");
extern const char msg_insertFailed[] __asm__("s_082624dc");

int sDataCtrl_Startup_Evnt(struct DataCtrl *c, void *ev) __asm__("FUN_080615b8");

int sDataCtrl_Startup_Evnt(struct DataCtrl *c, void *ev)
{
    int ret = 0;
    struct DataCtrl_startupEvnt *e;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    } else {
        e->c = c;
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, e, DCtrl_GcfMsgMgr_Event_StartupCB) != 0) {
            internStarRec_PAL_free(e);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
