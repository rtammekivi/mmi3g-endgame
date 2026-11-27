/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

struct MediaRm_connState {
    struct MediaRm *m;
    int state;
    int output;
    int codec;
    int rc;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int MediaRm_ConnectionStateID(const char *s, int *out) __asm__("FUN_082310f8");
int MediaRm_CodingID(const char *s, int *out) __asm__("FUN_08231130");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sMediaRm_ConnectionStateEvent(void) __asm__("FUN_082300b0");

extern const char msg_noEvnt[] __asm__("s_0838ece4");
extern const char str_connState[] __asm__("s_0838ed28");
extern const char msg_connState[] __asm__("s_0838ed3c");
extern const char str_output[] __asm__("s_0838eda0");
extern const char msg_output[] __asm__("s_0838eda8");
extern const char msg_stateId[] __asm__("s_0838ee00");
extern const char str_codecType[] __asm__("s_0838ee44");
extern const char msg_codecType[] __asm__("s_0838ee50");
extern const char str_rcHandle[] __asm__("s_0838eeac");
extern const char msg_rcHandle[] __asm__("s_0838eeb8");
extern const char msg_mallocFailed[] __asm__("s_0838ef14");
extern const char msg_insertFailed[] __asm__("s_0838ef54");

int sMediaRm_EvntConnectionState(struct MediaRm *m, void *ev) __asm__("FUN_08200144");

int sMediaRm_EvntConnectionState(struct MediaRm *m, void *ev)
{
    int ret = 0;
    const char *stateStr = 0;
    const char *outputStr = 0;
    int state = 0;
    int output;
    int *codec;
    int *rc;
    struct MediaRm_connState *cs;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_connState, &stateStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_connState);
    } else if (MediaRm_ConnectionStateID(stateStr, &state) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_stateId);
    } else if (GCFStruct_GetIdentifier(ev, str_output, &outputStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_output);
    } else if (MediaRm_CodingID(outputStr, &output) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_stateId);
    } else if (GCFStruct_GetInteger(ev, str_codecType, &codec) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_codecType);
    } else if (GCFStruct_GetInteger(ev, str_rcHandle, &rc) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_rcHandle);
    } else {
        cs = internStarRec_PAL_malloc(sizeof(*cs));
        if (cs == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            cs->m = m;
            cs->state = state;
            cs->codec = *codec;
            cs->output = output;
            cs->rc = *rc;
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, cs, sMediaRm_ConnectionStateEvent) != 0) {
                internStarRec_PAL_free(cs);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
