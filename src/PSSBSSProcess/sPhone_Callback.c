/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneCall {
    unsigned int state;
    int f04;
    char num[0x16c - 0x08];
};

struct sPhoneDial {
    int active;
    char *digits;
    int callIdx;
    int pos;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xec - 0x10];
    struct sPhoneCall call[8];
    char padc4c[0xc5c - 0xc4c];
    const char *lineState;
    const char *lineCause;
    char padc64[0xc88 - 0xc64];
    int phoneType;
    char padc8c[0xef8 - 0xc8c];
    void *infoSema;
    int infoReady;
    char padf00[0xf88 - 0xf00];
    int inbandRinging;
    struct {
        unsigned int f0 : 20;
        unsigned int handsfree : 1;
        unsigned int f21 : 11;
    } flags;
    void *eventMgr;
    int callActive;
    int callHeld;
    char padf9c[0xfa0 - 0xf9c];
    int handsfreeReq;
    int handsfreeSet;
    int handsfreeMode;
    int pbType;
    int pbCount;
    char pbName[40];
    int pbState;
    int privacyMode;
    int cradleState;
    char padfe8[0xff0 - 0xfe8];
    int tempState;
    int powerState;
    char padff8[0xffc - 0xff8];
    struct sPhoneDial dial;
    char pad100c[0x1018 - 0x100c];
    int mobileStandard;
};

struct sPhoneMsg {
    int f00;
    int type;
    int sub;
    int f0c;
    int event;
    unsigned int data;
    int data2;
    char pbName[40];
    int pbState;
};

struct sPhoneCallEv {
    int idx;
    struct sPhoneCall call;
    int more;
};

struct sPhoneCmd {
    int id;
    int type;
    union {
        char *str;
        int i;
    } arg;
    char pad0c[0x48 - 0x0c];
    long flags;
};

struct sPhoneEvData {
    struct sPhone *p;
    struct sPhoneMsg *msg;
};

typedef int (*ComposeFunc)(void *gcf, void *data);

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int EventMgr_Send(void *mgr, const char *name, void *data, ComposeFunc compose) __asm__("FUN_080483b8");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
void sPhone_StripNumber(char *s) __asm__("FUN_08121c18");
int sPhone_SetHandsfreeMode(struct sPhone *p, int mode) __asm__("FUN_081290d0");
int sPhone_ProcessResponse(void *handle, struct sPhoneMsg *msg) __asm__("FUN_0812c620");
void sPhone_Callback(void *handle, struct sPhoneMsg *msg) __asm__("FUN_0812f964");

int sPhone_ModelCompose(void *gcf, void *data) __asm__("FUN_0813700c");
int sPhone_LockStateCompose(void *gcf, void *data) __asm__("FUN_08137058");
int sPhone_NetworkOperatorCompose(void *gcf, void *data) __asm__("FUN_08137100");
int sPhone_SimapCompose(void *gcf, void *data) __asm__("FUN_081371cc");
int sPhone_SignalQualityCompose(void *gcf, void *data) __asm__("FUN_08137278");
int sPhone_BatteryChargeCompose(void *gcf, void *data) __asm__("FUN_081372d8");
int sPhone_RegisterStateCompose(void *gcf, void *data) __asm__("FUN_08137314");
int sPhone_TempStateCompose(void *gcf, void *data) __asm__("FUN_081373a8");
int sPhone_SMSReceivedCompose(void *gcf, void *data) __asm__("FUN_08137430");
int sPhone_SMSMemStateCompose(void *gcf, void *data) __asm__("FUN_081374f0");
int sPhone_SMSDeliverCompose(void *gcf, void *data) __asm__("FUN_08137568");
int sPhone_PowerStateCompose(void *gcf, void *data) __asm__("FUN_08137690");
int sPhone_DriverErrorCompose(void *gcf, void *data) __asm__("FUN_081377e4");
int sPhone_SimStateCompose(void *gcf, void *data) __asm__("FUN_08137824");
int sPhone_LocalSimStateCompose(void *gcf, void *data) __asm__("FUN_081378a0");
int sPhone_InbandRingingCompose(void *gcf, void *data) __asm__("FUN_081378f4");
int sPhone_EchoCancellationCompose(void *gcf, void *data) __asm__("FUN_08137940");
int sPhone_CradleStateCompose(void *gcf, void *data) __asm__("FUN_0813798c");
int sPhone_SuppServiceCompose(void *gcf, void *data) __asm__("FUN_081379f4");
int sPhone_LineStateCompose(void *gcf, void *data) __asm__("FUN_08137bec");
int sPhone_UnknownCompose(void *gcf, void *data) __asm__("FUN_08137ca8");
int sPhone_CallListCompose(void *gcf, void *data) __asm__("FUN_08137ce4");
int sPhone_PhonebookEntryCompose(void *gcf, void *data) __asm__("FUN_08137d1c");
int sPhone_ClirCompose(void *gcf, void *data) __asm__("FUN_08138128");
int sPhone_ColpCompose(void *gcf, void *data) __asm__("FUN_081381e0");
int sPhone_ColrCompose(void *gcf, void *data) __asm__("FUN_08138234");
int sPhone_ClipCompose(void *gcf, void *data) __asm__("FUN_08138288");
int sPhone_CallWaitingCompose(void *gcf, void *data) __asm__("FUN_081382dc");
int sPhone_CallForwardCompose(void *gcf, void *data) __asm__("FUN_081383e8");
int sPhone_FacilityLockCompose(void *gcf, void *data) __asm__("FUN_081385a0");
int sPhone_UssdCompose(void *gcf, void *data) __asm__("FUN_08138768");
int sPhone_ImeiCompose(void *gcf, void *data) __asm__("FUN_081387dc");
int sPhone_DriverInfoCompose(void *gcf, void *data) __asm__("FUN_0813adac");
int sPhone_SupportedFeaturesCompose(void *gcf, void *data) __asm__("FUN_0813be1c");
int sPhone_DebugEerCompose(void *gcf, void *data) __asm__("FUN_0813c0a8");
int sPhone_ReleaseCauseExtCompose(void *gcf, void *data) __asm__("FUN_0813c280");
int sPhone_MobileStandardCompose(void *gcf, void *data) __asm__("FUN_0813c4d0");
int sPhone_PbChangedCompose(void *gcf, void *data) __asm__("FUN_0813c6e4");
int sPhone_PrivacyModeCompose(void *gcf, void *data) __asm__("FUN_0813c7a8");

extern const char msg_cbInvalid[] __asm__("s_08326ec8");
extern const char ev_model[] __asm__("s_083175d8");
extern const char ev_lockState[] __asm__("s_083175e8");
extern const char ev_networkOperator[] __asm__("s_08317620");
extern const char ev_simap[] __asm__("s_083219b0");
extern const char ev_signalQuality[] __asm__("s_0831763c");
extern const char ev_batteryCharge[] __asm__("s_08317654");
extern const char ev_registerState[] __asm__("s_0831766c");
extern const char ev_tempState[] __asm__("s_08317684");
extern const char ev_smsReceived[] __asm__("s_08317698");
extern const char ev_smsMemState[] __asm__("s_083176b0");
extern const char ev_powerState[] __asm__("s_083176c8");
extern const char ev_driverError[] __asm__("s_08321970");
extern const char ev_simState[] __asm__("s_083176dc");
extern const char ev_localSimState[] __asm__("s_083176f0");
extern const char ev_inbandRinging[] __asm__("s_08317708");
extern const char ev_supportedFeatures[] __asm__("s_08317850");
extern const char ev_echoCancellation[] __asm__("s_08317720");
extern const char ev_cradleState[] __asm__("s_0831773c");
extern const char ev_debugEer[] __asm__("s_0831786c");
extern const char ev_releaseCauseExt[] __asm__("s_08317880");
extern const char ev_suppService[] __asm__("s_083177e8");
extern const char ev_mobileStandard[] __asm__("s_0831789c");
extern const char msg_peSetHandsfree[] __asm__("s_08326eec");
extern const char ev_pbChanged[] __asm__("s_083178cc");
extern const char ev_privacyMode[] __asm__("s_083178e0");
extern const char ls_free[] __asm__("s_08317964");
extern const char ls_connected[] __asm__("s_08326f28");
extern const char ls_causeDevice[] __asm__("s_08326f44");
extern const char ls_causeNormal[] __asm__("s_0831797c");
extern const char ev_lineState[] __asm__("s_08321988");
extern const char msg_peSend[] __asm__("s_08326f64");
extern const char ev_unknown[] __asm__("s_083175c4");
extern const char msg_cbEvent[] __asm__("s_08326f94");
extern const char msg_ieInvalid[] __asm__("s_08326fc8");
extern const char ev_callList[] __asm__("s_0831760c");
extern const char msg_ieSend[] __asm__("s_08326ff8");
extern const char msg_ieMemcpy[] __asm__("s_0832702c");
extern const char msg_ieCalloc[] __asm__("s_08327064");
extern const char msg_ieStrcpy[] __asm__("s_0832709c");
extern const char msg_ieExecute[] __asm__("s_083270d4");
extern const char ev_phonebookEntry[] __asm__("s_0831dd2c");
extern const char ev_smsDeliver[] __asm__("s_083178b4");
extern const char ev_facilityLock[] __asm__("s_08317818");
extern const char ev_ussd[] __asm__("s_08317830");
extern const char ev_imei[] __asm__("s_08317840");
extern const char ev_clir[] __asm__("s_08317778");
extern const char ev_colp[] __asm__("s_08317788");
extern const char ev_colr[] __asm__("s_08317798");
extern const char ev_clip[] __asm__("s_083177a8");
extern const char ev_callWaiting[] __asm__("s_083177b8");
extern const char ev_callForward[] __asm__("s_083177d0");
extern const char ev_driverInfo[] __asm__("s_08317800");
extern const char msg_ieSemaSignal[] __asm__("s_08327108");
extern const char msg_cbInfo[] __asm__("s_08327144");
extern const char msg_cbResponse[] __asm__("s_0832717c");

static inline int sPhone_ProcessEvent(void *handle, struct sPhoneMsg *msg)
{
    int err;
    int hf;
    const char *name2;
    ComposeFunc compose2;
    const char *name;
    ComposeFunc compose;
    int r;
    struct sPhone *p;

    err = 0;
    compose = 0;
    name2 = 0;
    compose2 = 0;
    name = 0;
    p = handle;

    switch (msg->event) {
    case 0xd:
        name = ev_model;
        compose = sPhone_ModelCompose;
        break;
    case 7:
        if (msg->data != 1) {
            name = ev_lockState;
            compose = sPhone_LockStateCompose;
        }
        break;
    case 0xa:
        name = ev_networkOperator;
        compose = sPhone_NetworkOperatorCompose;
        break;
    case 0x10:
        name = ev_simap;
        compose = sPhone_SimapCompose;
        break;
    case 0xe:
        name = ev_signalQuality;
        compose = sPhone_SignalQualityCompose;
        break;
    case 0xf:
        name = ev_batteryCharge;
        compose = sPhone_BatteryChargeCompose;
        break;
    case 0xc:
        name = ev_registerState;
        compose = sPhone_RegisterStateCompose;
        break;
    case 0x16:
        name = ev_tempState;
        compose = sPhone_TempStateCompose;
        p->tempState = msg->data;
        break;
    case 0x14:
        name = ev_smsReceived;
        compose = sPhone_SMSReceivedCompose;
        break;
    case 0x13:
        name = ev_smsMemState;
        compose = sPhone_SMSMemStateCompose;
        break;
    case 0xb:
        name = ev_powerState;
        compose = sPhone_PowerStateCompose;
        if (p->phoneType == 1) {
            if (msg->data == 0) {
                if (p->powerState == 3)
                    name = 0;
                else
                    p->powerState = msg->data;
            } else if (msg->data == 3) {
                if (p->powerState == 2)
                    name = 0;
                else
                    p->powerState = msg->data;
            } else
                p->powerState = msg->data;
        } else {
            p->powerState = msg->data;
            if (msg->data == 1)
                msg->data = 0;
        }
        if (msg->data == 6) {
            name2 = ev_driverError;
            compose2 = sPhone_DriverErrorCompose;
        }
        break;
    case 0x11:
        name = ev_simState;
        compose = sPhone_SimStateCompose;
        break;
    case 0x12:
        name = ev_localSimState;
        compose = sPhone_LocalSimStateCompose;
        break;
    case 6:
        name = ev_inbandRinging;
        compose = sPhone_InbandRingingCompose;
        p->inbandRinging = msg->data;
        break;
    case 0x17:
        name = ev_supportedFeatures;
        compose = sPhone_SupportedFeaturesCompose;
        break;
    case 9:
        name = ev_echoCancellation;
        compose = sPhone_EchoCancellationCompose;
        break;
    case 3:
        name = ev_cradleState;
        compose = sPhone_CradleStateCompose;
        if (msg->data == 1)
            p->cradleState = msg->data;
        break;
    case 4:
        name = ev_debugEer;
        compose = sPhone_DebugEerCompose;
        break;
    case 5:
        name = ev_releaseCauseExt;
        compose = sPhone_ReleaseCauseExtCompose;
        break;
    case 0x1a:
        name = ev_suppService;
        compose = sPhone_SuppServiceCompose;
        break;
    case 0x1b:
        name = ev_mobileStandard;
        compose = sPhone_MobileStandardCompose;
        break;
    case 0x1c:
        p->handsfreeReq = msg->data;
        if (sPhone_SetHandsfreeMode(p, p->flags.handsfree) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_peSetHandsfree);
            err = 1;
        }
        break;
    case 0x1d:
        p->handsfreeSet = 1;
        p->handsfreeMode = msg->data;
        if (sPhone_SetHandsfreeMode(p, p->flags.handsfree) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_peSetHandsfree);
            err = 1;
        }
        break;
    case 0x1e:
        p->pbType = msg->data;
        p->pbCount = msg->data2;
        StarRec_PAL_strncpy(p->pbName, msg->pbName, sizeof(p->pbName));
        p->pbState = msg->pbState;
        name = ev_pbChanged;
        compose = sPhone_PbChangedCompose;
        break;
    case 0x1f:
        p->privacyMode = msg->data;
        name = ev_privacyMode;
        compose = sPhone_PrivacyModeCompose;
        break;
    case 2:
        hf = (msg->data >> 20) & 1;
        {
            const char *ls = ls_free;
            if (msg->data & 0x2070)
                ls = ls_connected;
            if (StarRec_PAL_strcmp(p->lineState, ls) != 0 || p->callActive != 0) {
                p->lineState = ls;
                p->lineCause = ls_causeDevice;
                if (p->callActive != 0 || p->callHeld != 0)
                    p->lineCause = ls_causeNormal;
                if (((msg->data >> 4) & 7) == 0 || (p->flags.handsfree) == 1) {
                    r = EventMgr_Send(p->eventMgr, ev_lineState, p, sPhone_LineStateCompose);
                    if (r != 0 && r != 3) {
                        CDispatcher_SendError2Router(p->owner, msg_peSend);
                        err = 1;
                    }
                }
            }
        }
        if ((p->flags.handsfree) != hf) {
            if (sPhone_SetHandsfreeMode(p, hf) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_peSetHandsfree);
                err = 1;
            }
        }
        StarRec_PAL_memcpy(&p->flags, &msg->data, 4);
        p->callActive = 0;
        p->callHeld = 0;
        break;
    case 0x18:
    case 0x19:
        break;
    case 0x20:
        p->mobileStandard = msg->data;
        break;
    default:
        name = ev_unknown;
        compose = sPhone_UnknownCompose;
        break;
    }
    if (name != 0) {
        r = EventMgr_Send(p->eventMgr, name, msg, compose);
        if (r != 0 && r != 3) {
            CDispatcher_SendError2Router(p->owner, msg_peSend);
            err = 1;
        }
    }
    if (name2 != 0) {
        r = EventMgr_Send(p->eventMgr, name2, p, compose2);
        if (r != 0 && r != 3) {
            CDispatcher_SendError2Router(p->owner, msg_peSend);
            err = 1;
        }
    }
    return err;
}

static inline int sPhone_ProcessInfoEvent(struct sPhone *p, struct sPhoneMsg *msg)
{
    int err = 0;
    const char *name = 0;
    ComposeFunc compose = 0;
    const char *name2 = 0;
    ComposeFunc compose2 = 0;
    int n7 = 0;
    int n = 0;
    int r;
    int i;
    struct sPhoneCallEv *ev;
    struct sPhoneCmd cmd;
    struct sPhoneEvData d;

    if (p == 0)
        err = 1;
    else if (msg == 0) {
        CDispatcher_SendError2Router(p->owner, msg_ieInvalid);
        err = 1;
    } else {
        switch (msg->event) {
        case 6:
            ev = (struct sPhoneCallEv *)msg->data;
            if (p->call[ev->idx].state - 1 <= 1 && ev->call.state == 4) {
                StarRec_PAL_memset(&p->call[ev->idx], 0, sizeof(p->call[0]));
                r = EventMgr_Send(p->eventMgr, ev_callList, p, sPhone_CallListCompose);
                if (r != 0 && r != 3) {
                    err = 1;
                    CDispatcher_SendError2Router(p->owner, msg_ieSend);
                }
            } else if (p->call[ev->idx].state - 1 <= 1 && ev->call.state == 0 && p->dial.active != 0) {
                p->dial.active = 0;
                internStarRec_PAL_free(p->dial.digits);
                p->dial.digits = 0;
            }
            if (StarRec_PAL_memcpy(&p->call[ev->idx], &ev->call, sizeof(p->call[0])) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_ieMemcpy);
                err = 1;
                break;
            }
            if (p->call[ev->idx].num[0] == '>') {
                p->call[ev->idx].num[0] = p->call[ev->idx].num[1];
                p->call[ev->idx].num[1] = p->call[ev->idx].num[2];
                p->call[ev->idx].num[2] = p->call[ev->idx].num[3];
                p->call[ev->idx].num[3] = '#';
                p->call[ev->idx].num[4] = 0;
            } else if (p->call[ev->idx].num[0] == '?')
                p->call[ev->idx].num[0] = 0;
            else
                sPhone_StripNumber(p->call[ev->idx].num);
            if (ev->more == 0) {
                for (i = 0; i < 7; i++) {
                    if (p->call[i].state != 0) {
                        n++;
                        if (p->call[i].state == 7) n7++;
                    }
                }
                if (n == n7) {
                    for (i = 0; i < 7; i++)
                        if (p->call[i].state == 7)
                            p->call[i].state = 4;
                }
                r = EventMgr_Send(p->eventMgr, ev_callList, p, sPhone_CallListCompose);
                if (r != 0 && r != 3) {
                    err = 1;
                    CDispatcher_SendError2Router(p->owner, msg_ieSend);
                }
            }
            if (p->dial.active != 0) {
                if ((ev->call.state == 0 || ev->call.state == 6) && ev->idx + 1 == p->dial.callIdx) {
                    p->dial.active = 0;
                    internStarRec_PAL_free(p->dial.digits);
                    p->dial.digits = 0;
                } else if (ev->call.state == 5 && ev->idx + 1 == p->dial.callIdx) {
                    cmd.id = 0;
                    cmd.type = 24;
                    cmd.arg.i = 0;
                    cmd.flags = 1;
                    p->dial.pos = 0;
                    cmd.arg.str = internStarRec_PAL_calloc(2, 1);
                    if (cmd.arg.str == 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ieCalloc);
                        err = 1;
                    } else if (StarRec_PAL_strncpy(cmd.arg.str, p->dial.digits + p->dial.pos, 1) == 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ieStrcpy);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, 0) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ieExecute);
                        err = 1;
                    }
                    if (err != 0) {
                        if (cmd.arg.str != 0)
                            internStarRec_PAL_free(cmd.arg.str);
                        p->dial.active = 0;
                        internStarRec_PAL_free(p->dial.digits);
                        p->dial.digits = 0;
                    }
                }
            }
            break;
        case 0xb:
            name = ev_phonebookEntry;
            compose = sPhone_PhonebookEntryCompose;
            break;
        case 0xc:
            name2 = ev_smsDeliver;
            compose2 = sPhone_SMSDeliverCompose;
            break;
        case 1:
            compose = sPhone_FacilityLockCompose;
            name = ev_facilityLock;
            break;
        case 9:
            name = ev_ussd;
            compose = sPhone_UssdCompose;
            break;
        case 0xa:
            compose = sPhone_ImeiCompose;
            name = ev_imei;
            break;
        case 5:
            compose = sPhone_ClirCompose;
            name = ev_clir;
            break;
        case 7:
            name = ev_colp;
            compose = sPhone_ColpCompose;
            break;
        case 8:
            name = ev_colr;
            compose = sPhone_ColrCompose;
            break;
        case 4:
            name = ev_clip;
            compose = sPhone_ClipCompose;
            break;
        case 3:
            switch (((struct sPhoneCallEv *)msg->data)->call.state) {
            case 1:
            case 2:
            case 4:
            case 8:
            case 16:
            case 32:
            case 64:
            case 128:
                name = ev_callWaiting;
                compose = sPhone_CallWaitingCompose;
                break;
            }
            break;
        case 2:
            name = ev_callForward;
            compose = sPhone_CallForwardCompose;
            break;
        case 0xd:
            name = ev_driverInfo;
            compose = sPhone_DriverInfoCompose;
            break;
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            break;
        case 0x14:
            p->infoReady = 1;
            if (StarRec_PAL_SemaSignal(p->infoSema) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ieSemaSignal);
                err = 1;
            }
            break;
        }
        if (name != 0) {
            r = EventMgr_Send(p->eventMgr, name, msg, compose);
            if (r != 0 && r != 3) {
                err = 1;
                CDispatcher_SendError2Router(p->owner, msg_peSend);
            }
        }
        if (name2 != 0) {
            d.p = p;
            d.msg = msg;
            r = EventMgr_Send(p->eventMgr, name2, &d, compose2);
            if (r != 0 && r != 3) {
                CDispatcher_SendError2Router(p->owner, msg_peSend);
                err = 1;
            }
        }
    }
    return err;
}

void sPhone_Callback(void *handle, struct sPhoneMsg *msg)
{
    struct sPhone *p;

    if (handle == 0)
        return;
    p = handle;
    if (msg == 0)
        CDispatcher_SendError2Router(p->owner, msg_cbInvalid);
    else if (msg->type == 1 && msg->sub == 6) {
        if (sPhone_ProcessEvent(p, msg) != 0)
            CDispatcher_SendError2Router(p->owner, msg_cbEvent);
    } else if (msg->type == 3 && msg->sub == 6) {
        if (sPhone_ProcessInfoEvent(handle, msg) != 0)
            CDispatcher_SendError2Router(p->owner, msg_cbInfo);
    } else if (msg->type == 2 || msg->type == 4)
        ;
    else if (sPhone_ProcessResponse(handle, msg) != 0)
        CDispatcher_SendError2Router(p->owner, msg_cbResponse);
}
