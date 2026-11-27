/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct PCtrl_nadPower {
    struct PCtrl *p;
    int state;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_GetNADPowerStateID(const char *s, int *out) __asm__("FUN_081498b4");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Event_NADPowerCB(void *pEvt, int cmd) __asm__("FUN_08143450");

extern const char msg_noEvnt[] __asm__("s_08345148");
extern const char str_powerState[] __asm__("s_08345060");
extern const char msg_powerState[] __asm__("s_08345184");
extern const char msg_stateId[] __asm__("s_083451d8");
extern const char msg_mallocFailed[] __asm__("s_08345220");
extern const char msg_insertFailed[] __asm__("s_08345254");

int sPCtrl_EvntNADPower(struct PCtrl *p, void *ev) __asm__("FUN_0814ad14");

int sPCtrl_EvntNADPower(struct PCtrl *p, void *ev)
{
    int ret = 0;
    const char *stateStr = 0;
    int state = 3;
    struct PCtrl_nadPower *pp;

    if (p == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_powerState, &stateStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_powerState);
    } else if (PCtrl_GetNADPowerStateID(stateStr, &state) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_stateId);
    } else {
        pp = internStarRec_PAL_malloc(sizeof(*pp));
        if (pp == 0) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(pp, 0, sizeof(*pp));
            pp->p = p;
            pp->state = state;
            if (GCFMsgMgr_InsertEvent(p->gcfMsgMgr, pp, PCtrl_GcfMsgMgr_Event_NADPowerCB) != 0) {
                internStarRec_PAL_free(pp);
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
