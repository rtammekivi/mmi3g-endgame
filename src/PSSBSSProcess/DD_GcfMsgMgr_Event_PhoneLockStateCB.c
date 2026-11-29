/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[112];
    int simReady;
    int phoneAvail;
    char pad124[4];
    int btAvail;
    int devAvail;
};

struct DD_lockStateData {
    struct DD *m;
    int lockState;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int sDeviceData_CheckAvailability(struct DD *m, int btAvail, int devAvail, int simReady, int phoneAvail) __asm__("FUN_0807c114");

extern const char msg_checkFailed[] __asm__("s_08289038");
extern const char msg_aborted[] __asm__("s_08289098");
extern const char msg_discarded[] __asm__("s_082890e4");

void DD_GcfMsgMgr_Event_PhoneLockStateCB(void *pCtx, int cmd) __asm__("FUN_0807c288");

void DD_GcfMsgMgr_Event_PhoneLockStateCB(void *pCtx, int cmd)
{
    struct DD_lockStateData *d = pCtx;

    if (pCtx == 0)
        return;
    if (d->m != 0) {
        if (cmd == 1) {
            if (DeviceData_GetControlMode(d->m) == 2) {
                if (sDeviceData_CheckAvailability(d->m, d->m->btAvail, d->m->devAvail, d->m->simReady, d->lockState == 1) != 1)
                    CDispatcher_SendError2Router(d->m->owner, msg_checkFailed);
            }
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(d->m->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(d->m->owner, msg_discarded);
    }
    StarRec_PAL_MemFree(d);
}
