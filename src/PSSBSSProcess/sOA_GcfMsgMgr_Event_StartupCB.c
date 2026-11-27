/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[12];
    void *mutex;
};

struct OA_evntData {
    struct OA *m;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int ObjectAccess_Open(struct OA *m) __asm__("FUN_0806bd44");
int sOA_Ready_Event(struct OA *m) __asm__("FUN_0806c1a0");

extern const char msg_waitFailed[] __asm__("s_082722bc");
extern const char msg_signalFailed[] __asm__("s_082723a8");
extern const char msg_aborted[] __asm__("s_082723fc");
extern const char msg_discarded[] __asm__("s_08272434");

void sOA_GcfMsgMgr_Event_StartupCB(void *pCtx, int cmd) __asm__("FUN_0806c440");

void sOA_GcfMsgMgr_Event_StartupCB(void *pCtx, int cmd)
{
    struct OA_evntData *d = pCtx;

    if (pCtx == 0)
        return;
    if (d->m != 0) {
        if (cmd == 1) {
            if (ObjectAccess_Open(d->m) == 1) {
                if (StarRec_PAL_MutexWait(d->m->mutex) != 0)
                    CDispatcher_SendError2Router(d->m->owner, msg_waitFailed);
                else {
                    sOA_Ready_Event(d->m);
                    if (StarRec_PAL_MutexSignal(d->m->mutex) != 0)
                        CDispatcher_SendError2Router(d->m->owner, msg_signalFailed);
                }
            }
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(d->m->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(d->m->owner, msg_discarded);
    }
    StarRec_PAL_MemFree(d);
}
