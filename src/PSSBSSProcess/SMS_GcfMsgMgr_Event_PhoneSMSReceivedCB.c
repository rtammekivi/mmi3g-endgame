/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
};

struct SMS_smsReceivedData {
    struct SMS *m;
    unsigned int memType;
    int index;
};

extern const char msg_failed[] __asm__("s_082a7150");
extern const char msg_aborted[] __asm__("s_082a719c");
extern const char msg_discarded[] __asm__("s_082a71e8");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int SMS_Received_Event(struct SMS *p, int a, int b) __asm__("FUN_080961d4");

void SMS_GcfMsgMgr_Event_PhoneSMSReceivedCB(void *pCtx, int cmd) __asm__("FUN_08091928");

void SMS_GcfMsgMgr_Event_PhoneSMSReceivedCB(void *pCtx, int cmd)
{
    struct SMS_smsReceivedData *d = pCtx;
    int mem;

    if (pCtx == 0)
        return;
    if (d->m != 0) {
        if (cmd == 1) {
            if (SMS_GetControlMode(d->m) == 2) {
                switch (d->memType) {
                case 0:
                    mem = 0;
                    break;
                case 1:
                    mem = 1;
                    break;
                case 2:
                    mem = 2;
                    break;
                default:
                    mem = 0;
                    break;
                }
                if (SMS_Received_Event(d->m, d->index, mem) != 0)
                    CDispatcher_SendError2Router(d->m->owner, msg_failed);
            }
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(d->m->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(d->m->owner, msg_discarded);
    }
    StarRec_PAL_MemFree(d);
}
