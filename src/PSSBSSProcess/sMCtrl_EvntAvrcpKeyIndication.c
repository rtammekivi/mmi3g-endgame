/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaCtrl {
    void *owner;
    char pad4[0x1c - 4];
    void *gcfMsgMgr;
};

struct MediaCtrl_keyInd {
    struct MediaCtrl *m;
    int key;
    int action;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int MCtrl_GetBssAvrcpKeyID(const char *s, int *out) __asm__("FUN_081fba20");
int MCtrl_GetBssAvrcpActionID(const char *s, int *out) __asm__("FUN_081fba3c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sMCtrl_AvrcpKeyIndicationEvent(void) __asm__("FUN_0822a8e0");

extern const char msg_noEvnt[] __asm__("s_0838a7a4");
extern const char str_key[] __asm__("s_0838a7ec");
extern const char msg_key[] __asm__("s_0838a7f0");
extern const char msg_keyId[] __asm__("s_0838a848");
extern const char str_action[] __asm__("s_0838a88c");
extern const char msg_action[] __asm__("s_0838a894");
extern const char msg_actionId[] __asm__("s_0838a8ec");
extern const char msg_mallocFailed[] __asm__("s_0838a934");
extern const char msg_insertFailed[] __asm__("s_0838a974");

int sMCtrl_EvntAvrcpKeyIndication(struct MediaCtrl *m, void *ev) __asm__("FUN_081fcc3c");

int sMCtrl_EvntAvrcpKeyIndication(struct MediaCtrl *m, void *ev)
{
    int ret = 0;
    const char *keyStr = 0;
    const char *actionStr = 0;
    int key = 0;
    int action = 0;
    struct MediaCtrl_keyInd *ki;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_key, &keyStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_key);
    } else if (MCtrl_GetBssAvrcpKeyID(keyStr, &key) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_keyId);
    } else if (GCFStruct_GetIdentifier(ev, str_action, &actionStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_action);
    } else if (MCtrl_GetBssAvrcpActionID(actionStr, &action) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_actionId);
    } else {
        ki = internStarRec_PAL_malloc(sizeof(*ki));
        if (ki == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            ki->m = m;
            ki->key = key;
            ki->action = action;
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, ki, sMCtrl_AvrcpKeyIndicationEvent) != 0) {
                internStarRec_PAL_free(ki);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
