/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
};

struct SMSEvent {
    struct SMS *sms;
    int state;
};

extern const char msg_failed[] __asm__("s_082aa3c0");
extern const char msg_discarded[] __asm__("s_082aa408");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sSMS_MemStateFromPhone(unsigned int state) __asm__("FUN_08090f1c");
int SMS_MemState_Event(struct SMS *p, int value) __asm__("FUN_08097654");

void SMS_GcfMsgMgr_Event_PhoneSMSMemStateCB(void *pEvent, int type) __asm__("FUN_08094e8c");

void SMS_GcfMsgMgr_Event_PhoneSMSMemStateCB(void *pEvent, int type)
{
    struct SMSEvent *ev = pEvent;
    struct SMS *sms;

    if (ev != 0 && (sms = ev->sms) != 0) {
        if (type == 1) {
            if (SMS_MemState_Event(sms, sSMS_MemStateFromPhone(ev->state)) != 0)
                CDispatcher_SendError2Router(ev->sms->owner, msg_failed);
        } else
            CDispatcher_SendInfo2Router(sms->owner, msg_discarded);
    }
    StarRec_PAL_free(ev);
}
