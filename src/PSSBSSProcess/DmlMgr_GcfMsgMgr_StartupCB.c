/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DmlMgr {
    void *owner;
};

struct DmlMgr_evntData {
    struct DmlMgr *m;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");

extern const char msg_aborted[] __asm__("s_0823fa28");
extern const char msg_discarded[] __asm__("s_0823fa60");

void DmlMgr_GcfMsgMgr_StartupCB(void *pCtx, int cmd) __asm__("FUN_08049ed0");

void DmlMgr_GcfMsgMgr_StartupCB(void *pCtx, int cmd)
{
    struct DmlMgr_evntData *d = pCtx;

    if (pCtx == 0)
        return;
    if (d->m != 0) {
        if (cmd == 1) {
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(d->m->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(d->m->owner, msg_discarded);
    }
    StarRec_PAL_MemFree(d);
}
