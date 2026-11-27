/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[176];
    int simReady;
    char pad184[708];
    int simState;
};

struct PB_simStateData {
    struct PB *m;
    int simState;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int Phonebook_GetControlMode(struct PB *m) __asm__("FUN_08053858");
int PB_Availability_EventV2(struct PB *m, int value) __asm__("FUN_080595a4");

extern const char msg_availFailed[] __asm__("s_0824db8c");
extern const char msg_aborted[] __asm__("s_0824dbd4");
extern const char msg_discarded[] __asm__("s_0824dc1c");

void PB_GcfMsgMgr_Event_PhoneSimStateCB(void *pCtx, int cmd) __asm__("FUN_0805403c");

void PB_GcfMsgMgr_Event_PhoneSimStateCB(void *pCtx, int cmd)
{
    struct PB_simStateData *d = pCtx;

    if (pCtx == 0)
        return;
    if (d->m != 0) {
        if (cmd == 1) {
            if (Phonebook_GetControlMode(d->m) == 2) {
                if (d->simState == 3)
                    d->m->simReady = 1;
                else
                    d->m->simReady = 0;
                if (d->m->simState != d->simState) {
                    if (PB_Availability_EventV2(d->m, d->m->simReady) != 0)
                        CDispatcher_SendError2Router(d->m->owner, msg_availFailed);
                }
            }
            d->m->simState = d->simState;
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(d->m->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(d->m->owner, msg_discarded);
    }
    StarRec_PAL_MemFree(d);
}
