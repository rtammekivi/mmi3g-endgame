/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
    char pad24[0x58 - 0x24];
    int simError;
};

struct PCtrl_simState {
    struct PCtrl *p;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_GetSIMStateID(const char *s, int *out) __asm__("FUN_081498d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Event_SIMErrorCB(void *pEvt, int cmd) __asm__("FUN_08143728");

extern const char msg_noEvnt[] __asm__("s_0834529c");
extern const char str_simState[] __asm__("s_083452dc");
extern const char msg_simState[] __asm__("s_083452e8");
extern const char msg_stateId[] __asm__("s_08345340");
extern const char msg_mallocFailed[] __asm__("s_08345388");
extern const char msg_insertFailed[] __asm__("s_083453d0");

int sPCtrl_EvntPhoneSIMState(struct PCtrl *p, void *ev) __asm__("FUN_0814adf8");

int sPCtrl_EvntPhoneSIMState(struct PCtrl *p, void *ev)
{
    int ret = 0;
    const char *stateStr = 0;
    int state = 0;
    struct PCtrl_simState *ps;

    if (p == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_simState, &stateStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_simState);
    } else if (PCtrl_GetSIMStateID(stateStr, &state) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_stateId);
    } else {
        ps = internStarRec_PAL_malloc(sizeof(*ps));
        if (ps == 0) {
            CDispatcher_SendError2Router(p->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(ps, 0, sizeof(*ps));
            ps->p = p;
            if (state == 4) {
                if (p->simError == 1)
                    internStarRec_PAL_free(ps);
                else {
                    p->simError = 1;
                    if (GCFMsgMgr_InsertEvent(p->gcfMsgMgr, ps, PCtrl_GcfMsgMgr_Event_SIMErrorCB) != 0) {
                        internStarRec_PAL_free(ps);
                        CDispatcher_SendError2Router(p->owner, msg_insertFailed);
                    }
                }
            } else {
                p->simError = 0;
                internStarRec_PAL_free(ps);
            }
        }
    }
    return ret;
}
