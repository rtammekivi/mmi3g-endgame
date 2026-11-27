/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

struct MediaPlayer_keyInd {
    struct MediaPlayer *m;
    int pad4;
    int key;
    int action;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int MPlayer_BssAvrcpKey_fromStr(const char *s, int *out) __asm__("FUN_081fd278");
int MPlayer_KeyAction_fromStr(const char *s, int *out) __asm__("FUN_081fd2b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sMediaPlayer_AvrcpKeyIndicationEvent(void) __asm__("FUN_0822ed60");

extern const char msg_noEvnt[] __asm__("s_0838d2e4");
extern const char str_key[] __asm__("s_0838d330");
extern const char msg_key[] __asm__("s_0838d334");
extern const char msg_keyId[] __asm__("s_0838d390");
extern const char str_action[] __asm__("s_0838d3e0");
extern const char msg_action[] __asm__("s_0838d3e8");
extern const char msg_actionId[] __asm__("s_0838d448");
extern const char msg_mallocFailed[] __asm__("s_0838d49c");
extern const char msg_insertFailed[] __asm__("s_0838d4e0");

int sMediaPlayer_EvntAvrcpKeyIndication(struct MediaPlayer *m, void *ev) __asm__("FUN_081fe0d4");

int sMediaPlayer_EvntAvrcpKeyIndication(struct MediaPlayer *m, void *ev)
{
    int ret = 0;
    const char *keyStr = 0;
    const char *actionStr = 0;
    int key = 0;
    int action = 0;
    struct MediaPlayer_keyInd *ki;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_key, &keyStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_key);
    } else if (MPlayer_BssAvrcpKey_fromStr(keyStr, &key) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_keyId);
    } else if (GCFStruct_GetIdentifier(ev, str_action, &actionStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_action);
    } else if (MPlayer_KeyAction_fromStr(actionStr, &action) != 0) {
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
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, ki, sMediaPlayer_AvrcpKeyIndicationEvent) != 0) {
                internStarRec_PAL_free(ki);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
