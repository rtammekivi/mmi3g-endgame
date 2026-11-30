/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[256];
    int simReady;
    int phoneAvail;
    char pad268[4];
    int btAvail;
};

struct SMS_lockStateData {
    struct SMS *m;
    int lockState;
};

extern const char msg_checkFailed[] __asm__("s_082a823c");
extern const char msg_aborted[] __asm__("s_082a829c");
extern const char msg_discarded[] __asm__("s_082a82e8");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int sSMS_CheckAvailability(struct SMS *m, int btAvail, int simReady, int phoneAvail) __asm__("FUN_0809298c");

void SMS_GcfMsgMgr_Event_PhoneLockStateCB(void *pCtx, int cmd) __asm__("FUN_08092b00");

void SMS_GcfMsgMgr_Event_PhoneLockStateCB(void *pCtx, int cmd)
{
    struct SMS_lockStateData *d = pCtx;

    if (pCtx == 0)
        return;
    if (d->m != 0) {
        if (cmd == 1) {
            if (SMS_GetControlMode(d->m) == 2) {
                if (sSMS_CheckAvailability(d->m, d->m->btAvail, d->m->simReady, d->lockState == 1) != 1)
                    CDispatcher_SendError2Router(d->m->owner, msg_checkFailed);
            }
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(d->m->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(d->m->owner, msg_discarded);
    }
    StarRec_PAL_MemFree(d);
}
