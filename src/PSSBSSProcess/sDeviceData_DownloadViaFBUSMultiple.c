/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DdFbusSupport {
    int storage[12];
    int unrestricted;
};

struct DD {
    void *owner;
    char pad004[0x8c - 0x004];
    unsigned int flags;
    char address[0xa4 - 0x90];
    char phoneModelData[0xec - 0xa4];
    void *msgQueue;
    char pad0f0[0x4fc - 0x0f0];
    struct DdFbusSupport fbus;
    struct DdFbusSupport fbusL2c;
    char pad564[0x59c - 0x564];
    int inserting;
    char pad5a0[0x638 - 0x5a0];
    int downloadTimeout;
    char pad63c[0x6ac - 0x63c];
    unsigned int fbusRetries;
    unsigned int fbusWaits;
};

struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct DdMsg {
    unsigned int type;
    union { int result; } u;
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int StarRec_PAL_MsgQueueReceive(void *q, struct DdMsg **msg) __asm__("FUN_08047adc");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int sDeviceData_DeleteMsgQueueData(struct DD *m, struct DdMsg **pp) __asm__("FUN_0807b8e4");
int sDeviceData_ClearMsgQueue(struct DD *m) __asm__("FUN_0807b964");
int sDeviceData_DataAccessGetPhonebooks(struct DD *m, int service) __asm__("FUN_0807bbc4");
int DeviceData_GetBreakDownload(struct DD *m) __asm__("FUN_0807be2c");
int sDeviceData_FlowControl(struct DD *m, unsigned int level) __asm__("FUN_0807f160");
int DD_DAOpen_Call(struct DD *m, const char *pCommInstName, int handle, const char *pService,
    const char *pVcardFormat) __asm__("FUN_080852ec");
int DD_DAClose_Call(struct DD *m) __asm__("FUN_080855c0");
int DD_DAConnect_Call(struct DD *m) __asm__("FUN_08085754");
int DD_DASetEventDestination_Call(struct DD *m) __asm__("FUN_080858e8");
int DD_DASelectModel_Call(struct DD *m, void *pPhoneModelData) __asm__("FUN_08085d5c");
int DD_DADisconnect_Call(struct DD *m) __asm__("FUN_08086004");
int DD_BssFbusOpen_Call(struct DD *p, int mode, int *pSvcHandle) __asm__("FUN_080861a8");
int DD_BssFbusClose_Call(struct DD *p, int handle) __asm__("FUN_080863e4");
int DD_BssFbusConnect_Call(struct DD *p, int handle, const char *address) __asm__("FUN_08086598");
int DD_BssFbusDisconnect_Call(struct DD *p, int handle, const char *address) __asm__("FUN_08086724");
int DD_DAPhoneBookCancel_Call(struct DD *m) __asm__("FUN_080868c0");
int DD_DAGetSystemStatus_Call(struct DD *m, int *pStatus) __asm__("FUN_08086de0");
int DeviceData_FromPhoneResult(int r) __asm__("FUN_08089c34");
int DeviceData_DAReadPhoneBook_AsyncCall(struct DD *m, int type) __asm__("FUN_0808bb08");
int DeviceData_InsertExtendedData(struct DD *m, void *entry, int type, int phone, int *inserted)
    __asm__("FUN_0808fe34");

extern const char str_serviceFbus[] __asm__("s_0828898c");
extern const char str_serviceFbusL2c[] __asm__("s_082889a0");
extern const char msg_notOpen[] __asm__("s_0828c988");
extern const char msg_breakMultiple[] __asm__("s_0828c9d0");
extern const char msg_break[] __asm__("s_0828ca10");
extern const char msg_tryL2cap[] __asm__("s_0828ca48");
extern const char msg_tryRfcomm[] __asm__("s_0828ca80");
extern const char msg_l2capUnsupported[] __asm__("s_0828cabc");
extern const char msg_rfcommUnsupported[] __asm__("s_0828cb20");
extern const char msg_fbusOpenFailed[] __asm__("s_0828cb84");
extern const char msg_fbusConnectFailed[] __asm__("s_0828cbd0");
extern const char msg_setEventDestFailed[] __asm__("s_0828cc20");
extern const char str_formatNone[] __asm__("s_0828cc78");
extern const char str_bssFbus[] __asm__("s_0828cc8c");
extern const char msg_daOpenFailed[] __asm__("s_0828cc98");
extern const char msg_selectModelFailed[] __asm__("s_0828cce8");
extern const char msg_daConnectFailed[] __asm__("s_0828cd38");
extern const char msg_readPhoneBookFailed[] __asm__("s_0828cd8c");
extern const char msg_getStatusFailed[] __asm__("s_0828cde4");
extern const char msg_retry[] __asm__("s_0828ce30");
extern const char msg_getStatusTimeout[] __asm__("s_0828ce6c");
extern const char msg_nonEmptyQueue[] __asm__("s_0828cecc");
extern const char msg_timeout[] __asm__("s_0828cf10");
extern const char msg_receiveFailed[] __asm__("s_0828cf44");
extern const char msg_invalidEntry[] __asm__("s_0828cf90");
extern const char msg_retryDownload[] __asm__("s_0828cfcc");

int sDeviceData_DownloadViaFBUSMultiple(struct DD *m, int mode, int type, int phone) __asm__("FUN_0807f204");

static int sDeviceData_DownloadViaFBUS(struct DD *const m, const int mode, const int type, const int phone)
{
    struct MsgQueueStatus st;
    int handle;
    int sysStatus;
    struct DdMsg *msg;
    int inserted;
    int timeout;
    int fbusOpened;
    int connected;
    int daConnected;
    int reading;
    int cancelled;
    int l2c;
    const char *service;
    struct DdFbusSupport *support;
    int ret;
    int state;

    ret = 5;
    memset(&st, 0, sizeof(st));
    timeout = 0;
    handle = -1;
    msg = 0;
    fbusOpened = 0;
    connected = 0;
    daConnected = 0;
    reading = 0;
    cancelled = 0;
    l2c = 0;
    service = 0;
    support = 0;
    inserted = 0;

    state = 1;
    if (m != 0) {
            __asm__ ("" : "+r" (state) : "r" (state), "r" (state), "r" (state));
        do {
            switch (DeviceData_GetControlMode(m)) {
            case 0:
                state = 17;
                break;
            case 1:
                state = 17;
                ret = 6;
                break;
            case 2:
                break;
            case 3:
                state = 0;
                break;
            case 4:
                state = 0;
                break;
            case 5:
                state = 0;
                break;
            default:
                state = 0;
                break;
            }
            if (DeviceData_GetBreakDownload(m) == 1) {
                ret = 6;
                state = 17;
                CDispatcher_SendError2Router(m->owner, msg_break);
            }
            switch (state) {
            case 1:
                if (mode == 5) {
                    support = &m->fbusL2c;
                    l2c = 1;
                    service = str_serviceFbusL2c;
                    CDispatcher_SendInfo2Router(m->owner, msg_tryL2cap);
                } else {
                    support = &m->fbus;
                    l2c = 0;
                    service = str_serviceFbus;
                    CDispatcher_SendInfo2Router(m->owner, msg_tryRfcomm);
                }
                state = 2;
                break;
            case 2:
                state = 0;
                if (support != 0) {
                    state = 3;
                    if (support->unrestricted == 0 && sDeviceData_DataAccessGetPhonebooks(m, mode) != 1) {
                        ret = 2;
                        state = 0;
                    }
                }
                break;
            case 3:
                state = 0;
                if (support != 0) {
                    state = 4;
                    if (support->storage[type] == 0) {
                        if (mode == 5)
                            CDispatcher_SendInfo2Router(m->owner, msg_l2capUnsupported);
                        else
                            CDispatcher_SendInfo2Router(m->owner, msg_rfcommUnsupported);
                        state = 0;
                        ret = 2;
                    }
                }
                break;
            case 4:
                if (DD_BssFbusOpen_Call(m, l2c, &handle) != 0) {
                    state = 0;
                    CDispatcher_SendError2Router(m->owner, msg_fbusOpenFailed);
                } else {
                    state = 5;
                    fbusOpened = -1;
                }
                break;
            case 5:
                if (DD_BssFbusConnect_Call(m, handle, m->address) != 0) {
                    state = 17;
                    ret = 3;
                    CDispatcher_SendInfo2Router(m->owner, msg_fbusConnectFailed);
                } else {
                    m->flags |= 1;
                    state = 6;
                    connected = -1;
                }
                break;
            case 6:
                state = 7;
                if (DD_DASetEventDestination_Call(m) != 0) {
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_setEventDestFailed);
                }
                break;
            case 7:
                state = 8;
                if (DD_DAOpen_Call(m, str_bssFbus, handle, service, str_formatNone) != 0) {
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_daOpenFailed);
                }
                break;
            case 8:
                state = 9;
                if (DD_DASelectModel_Call(m, m->phoneModelData) != 0) {
                    ret = 3;
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_selectModelFailed);
                }
                break;
            case 9:
                if (DD_DAConnect_Call(m) != 0) {
                    ret = 0;
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_daConnectFailed);
                } else {
                    state = 10;
                    daConnected = -1;
                }
                break;
            case 10:
                if (DeviceData_DAReadPhoneBook_AsyncCall(m, type) != 0) {
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_readPhoneBookFailed);
                } else {
                    state = 11;
                    reading = -1;
                }
                break;
            case 11:
                timeout = m->downloadTimeout;
                state = 13;
                break;
            case 13:
                if (MsgQueue_GetStatus(m->msgQueue, &st) != 0) {
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_getStatusFailed);
                } else {
                    state = 14;
                    if (st.count > 0) {
                        state = 17;
                        if (sDeviceData_FlowControl(m, st.count) == 1)
                            state = 15;
                    }
                }
                break;
            case 14:
                StarRec_PAL_msleep(200);
                state = 13;
                if (--timeout == 0) {
                    sysStatus = 0;
                    if (DD_DAGetSystemStatus_Call(m, &sysStatus) != 1) {
                        if (sysStatus == 2) {
                            state = 11;
                            CDispatcher_SendInfo2Router(m->owner, msg_retry);
                        } else if (MsgQueue_GetStatus(m->msgQueue, &st) != 0) {
                            state = 17;
                            CDispatcher_SendError2Router(m->owner, msg_getStatusTimeout);
                            ret = 11;
                        } else if (st.count > 0 && sDeviceData_FlowControl(m, st.count) == 1) {
                            state = 15;
                            CDispatcher_SendInfo2Router(m->owner, msg_nonEmptyQueue);
                        } else {
                            CDispatcher_SendError2Router(m->owner, msg_timeout);
                            state = 17;
                            ret = 11;
                        }
                    } else {
                        CDispatcher_SendError2Router(m->owner, msg_timeout);
                        state = 17;
                        ret = 11;
                    }
                }
                break;
            case 15:
                sDeviceData_DeleteMsgQueueData(m, &msg);
                if (StarRec_PAL_MsgQueueReceive(m->msgQueue, &msg) != 0) {
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_receiveFailed);
                } else if (msg == 0) {
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_invalidEntry);
                } else {
                    switch (msg->type) {
                    case 1:
                        m->flags &= ~1;
                        reading = 0;
                        state = 17;
                        ret = 1;
                        if (msg->u.result != 1)
                            ret = DeviceData_FromPhoneResult(msg->u.result);
                        break;
                    case 2:
                        connected = 0;
                        if (cancelled == 0) {
                            DD_DAPhoneBookCancel_Call(m);
                            cancelled = 1;
                        }
                        ret = 6;
                        state = 13;
                        break;
                    case 3:
                        state = 16;
                        break;
                    default:
                        state = 17;
                        break;
                    }
                }
                break;
            case 16:
                if (msg == 0)
                    state = 17;
                else {
                    m->inserting = 1;
                    switch ((unsigned int)DeviceData_InsertExtendedData(m, &msg->u.result, type, phone, &inserted)) {
                    case 1:
                        state = 11;
                        break;
                    case 7:
                        state = 17;
                        ret = 7;
                        break;
                    case 10:
                        state = 17;
                        ret = 10;
                        break;
                    default:
                        state = 17;
                        break;
                    }
                    m->inserting = 0;
                }
                break;
            case 17:
                if (reading != 0)
                    DD_DAPhoneBookCancel_Call(m);
                if (daConnected != 0)
                    DD_DADisconnect_Call(m);
                if (connected != 0)
                    DD_BssFbusDisconnect_Call(m, handle, m->address);
                DD_DAClose_Call(m);
                if (fbusOpened != 0)
                    DD_BssFbusClose_Call(m, handle);
                state = 0;
                break;
            default:
                state = 0;
                break;
            }
        } while (state != 0);
        m->flags &= ~1;
        sDeviceData_DeleteMsgQueueData(m, &msg);
        sDeviceData_ClearMsgQueue(m);
    }
    return ret;
}

int sDeviceData_DownloadViaFBUSMultiple(struct DD *const m, const int mode, const int type, const int phone)
{
    unsigned int retries;
    unsigned int waits;
    unsigned int state;
    int ret;

    ret = 1;
    retries = 0;
    waits = 0;
    state = 0;
    if (m == 0)
        ret = 5;
    else {
        do {
            if (DeviceData_GetControlMode(m) != 2) {
                state = 3;
                ret = 6;
                CDispatcher_SendError2Router(m->owner, msg_notOpen);
            } else if (DeviceData_GetBreakDownload(m) == 1) {
                ret = 6;
                state = 3;
                CDispatcher_SendError2Router(m->owner, msg_breakMultiple);
            } else {
                switch (state) {
                case 0:
                    ret = sDeviceData_DownloadViaFBUS(m, mode, type, phone);
                    if (ret == 1 || ret == 2)
                        state = 3;
                    else
                        state = 1;
                    break;
                case 1:
                    state = 3;
                    if (retries++ < m->fbusRetries) {
                        state = 2;
                        waits = 0;
                        CDispatcher_SendInfo2Router(m->owner, msg_retryDownload);
                    }
                    break;
                case 2:
                    if (waits++ < m->fbusWaits)
                        StarRec_PAL_msleep(200);
                    else
                        state = 0;
                    break;
                default:
                    state = 3;
                    ret = 5;
                    break;
                }
            }
        } while (state != 3);
    }
    return ret;
}
