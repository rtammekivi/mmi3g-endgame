/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad04[0x90 - 0x04];
    char simAddress[18];
    char pad0a2[0x414 - 0xa2];
    void *nad;
    char pad418[0x42c - 0x418];
    char simData[0x16c];
    char pad598[0x6f0 - 0x598];
    char instance[4];
};

struct DD_simServiceData {
    struct DD *m;
    unsigned int event;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int DD_PhonePhoneCtrlGetInstanceProperties_Call(struct DD *m, void *instance, char *address) __asm__("FUN_08088a48");

extern const char s_zeroAddress[] __asm__("s_08288634");
extern const char msg_ignored[] __asm__("s_0828b350");
extern const char msg_notNad[] __asm__("s_0828b3a8");
extern const char msg_propsFailed[] __asm__("s_0828b410");
extern const char msg_badEvent[] __asm__("s_0828b470");
extern const char msg_aborted[] __asm__("s_0828b4a4");
extern const char msg_discarded[] __asm__("s_0828b4f4");

static void sDeviceData_SimServiceEvent(struct DD *m, unsigned int event)
{
    char address[18];

    if (m == 0)
        return;
    if (m->nad == 0) {
        CDispatcher_SendInfo2Router(m->owner, msg_notNad);
        return;
    }
    switch (event) {
    case 0:
        if (DD_PhonePhoneCtrlGetInstanceProperties_Call(m, m->instance, address) != 0)
            CDispatcher_SendError2Router(m->owner, msg_propsFailed);
        else {
            StarRec_PAL_memset(m->simData, 0, sizeof(m->simData));
            StarRec_PAL_memset(m->simAddress, 0, sizeof(m->simAddress));
            StarRec_PAL_strncpy(m->simAddress, address, sizeof(m->simAddress) - 1);
        }
        break;
    case 1:
    case 2:
        StarRec_PAL_memset(m->simAddress, 0, sizeof(m->simAddress));
        StarRec_PAL_strncpy(m->simAddress, s_zeroAddress, sizeof(m->simAddress) - 1);
        break;
    default:
        CDispatcher_SendError2Router(m->owner, msg_badEvent);
    }
}

void DD_GcfMsgMgr_Event_SimServiceEventCB(void *pCtx, int cmd) __asm__("FUN_0807df6c");

void DD_GcfMsgMgr_Event_SimServiceEventCB(void *pCtx, int cmd)
{
    struct DD_simServiceData *d = pCtx;

    if (pCtx == 0)
        return;
    if (d->m != 0) {
        if (cmd == 1) {
            if (DeviceData_GetControlMode(d->m) != 2)
                CDispatcher_SendInfo2Router(d->m->owner, msg_ignored);
            else
                sDeviceData_SimServiceEvent(d->m, d->event);
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(d->m->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(d->m->owner, msg_discarded);
    }
    internStarRec_PAL_free(d);
}
