/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
};

struct PB_evntData {
    struct PB *m;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");

extern const char msg_aborted[] __asm__("s_0824c0f4");
extern const char msg_discarded[] __asm__("s_0824c12c");

void PB_GcfMsgMgr_Event_StartupCB(void *pCtx, int cmd) __asm__("FUN_08052fc0");

void PB_GcfMsgMgr_Event_StartupCB(void *pCtx, int cmd)
{
    struct PB_evntData *d = pCtx;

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
