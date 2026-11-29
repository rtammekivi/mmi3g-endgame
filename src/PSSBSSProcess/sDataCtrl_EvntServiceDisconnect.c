/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataCtrl {
    void *owner;
    char pad04[0x4c - 0x04];
    void *gcfMsgMgr;
};

struct DataCtrl_svcDiscEvnt {
    struct DataCtrl *c;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
void DCtrl_GcfMsgMgr_Event_ServiceDisconnectCB(void *pEvt, int cmd) __asm__("FUN_080b5a2c");

extern const char msg_noEvnt[] __asm__("s_08262744");
extern const char key_handle[] __asm__("s_08262668");
extern const char msg_getHandle[] __asm__("s_0826278c");
extern const char msg_mallocFailed[] __asm__("s_082627e8");
extern const char msg_insertFailed[] __asm__("s_08262828");

int sDataCtrl_EvntServiceDisconnect(struct DataCtrl *c, void *ev) __asm__("FUN_080617c4");

int sDataCtrl_EvntServiceDisconnect(struct DataCtrl *c, void *ev)
{
    int ret = 0;
    int *handle = 0;
    struct DataCtrl_svcDiscEvnt *e;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, key_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_getHandle);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    } else {
        e->c = c;
        e->handle = *handle;
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, e, DCtrl_GcfMsgMgr_Event_ServiceDisconnectCB) != 0) {
            internStarRec_PAL_free(e);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
