/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl {
    void *owner;
};

struct PCtrl_phonePower {
    struct PCtrl *p;
    int state;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_GetPhonePowerStateID(const char *s, int *out) __asm__("FUN_08149898");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");

extern const char msg_noEvnt[] __asm__("s_08345020");
extern const char str_powerState[] __asm__("s_08345060");
extern const char msg_powerState[] __asm__("s_0834506c");
extern const char msg_stateId[] __asm__("s_083450c0");
extern const char msg_mallocFailed[] __asm__("s_0834510c");

int sPCtrl_EvntPhonePower(struct PCtrl *p, void *ev) __asm__("FUN_0814ac58");

int sPCtrl_EvntPhonePower(struct PCtrl *p, void *ev)
{
    int ret = 0;
    const char *stateStr = 0;
    int state = 0;
    struct PCtrl_phonePower *pp;

    if (p == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_powerState, &stateStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_powerState);
    } else if (PCtrl_GetPhonePowerStateID(stateStr, &state) != 0) {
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
        }
    }
    return ret;
}
