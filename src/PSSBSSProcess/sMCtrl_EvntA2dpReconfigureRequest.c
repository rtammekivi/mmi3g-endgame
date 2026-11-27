/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaCtrl {
    void *owner;
    char pad4[0x1c - 4];
    void *gcfMsgMgr;
};

struct MediaCtrl_svcDisconnect {
    struct MediaCtrl *m;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sMCtrl_A2dpReconfigureRequestEvent(void) __asm__("FUN_0822a774");

extern const char msg_noEvnt[] __asm__("s_08389d40");
extern const char str_handle[] __asm__("s_083892c8");
extern const char msg_handle[] __asm__("s_08389d8c");
extern const char msg_mallocFailed[] __asm__("s_08389de8");
extern const char msg_insertFailed[] __asm__("s_08389e2c");

int sMCtrl_EvntA2dpReconfigureRequest(struct MediaCtrl *m, void *ev) __asm__("FUN_081fc738");

int sMCtrl_EvntA2dpReconfigureRequest(struct MediaCtrl *m, void *ev)
{
    int ret = 0;
    int *handle = 0;
    struct MediaCtrl_svcDisconnect *sd;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, str_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_handle);
    } else {
        sd = internStarRec_PAL_malloc(sizeof(*sd));
        if (sd == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sd->m = m;
            sd->handle = *handle;
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, sd, sMCtrl_A2dpReconfigureRequestEvent) != 0) {
                internStarRec_PAL_free(sd);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
