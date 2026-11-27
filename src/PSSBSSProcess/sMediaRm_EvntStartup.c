/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sMediaRm_StartupEvent(void) __asm__("FUN_08230180");

extern const char msg_noEvnt[] __asm__("s_0838f250");
extern const char msg_mallocFailed[] __asm__("s_0838f28c");
extern const char msg_insertFailed[] __asm__("s_0838f2c4");

int sMediaRm_EvntStartup(struct MediaRm *m, void *ev) __asm__("FUN_08200450");

int sMediaRm_EvntStartup(struct MediaRm *m, void *ev)
{
    int ret = 0;
    struct MediaRm **p;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else {
        p = internStarRec_PAL_malloc(sizeof(*p));
        if (p == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            *p = m;
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, p, sMediaRm_StartupEvent) != 0) {
                internStarRec_PAL_free(p);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
