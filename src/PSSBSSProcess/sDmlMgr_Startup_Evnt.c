/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DmlMgr {
    void *owner;
    char pad4[0x14 - 4];
    void *gcfMsgMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sDmlMgr_StartupEvent(void) __asm__("FUN_08049ed0");

extern const char msg_noEvnt[] __asm__("s_082420f4");
extern const char msg_mallocFailed[] __asm__("s_08242130");
extern const char msg_insertFailed[] __asm__("s_08242168");

int sDmlMgr_Startup_Evnt(struct DmlMgr *m, void *ev) __asm__("FUN_0804c5d0");

int sDmlMgr_Startup_Evnt(struct DmlMgr *m, void *ev)
{
    int ret = 0;
    struct DmlMgr **p;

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
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, p, sDmlMgr_StartupEvent) != 0) {
                StarRec_PAL_MemFree(p);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
