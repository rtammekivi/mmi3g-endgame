/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DdPbapSupport {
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
    char pad0f0[0x494 - 0x0f0];
    struct DdPbapSupport pbap;
    char pad4c8[0x6cc - 0x4c8];
    char pbapAddress[0x734 - 0x6cc];
    int pbapHandle;
    char pad738[0x740 - 0x738];
    unsigned int pbapTimeout;
};

struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct DdMsg {
    unsigned int type;
    int result;
};

void *memset(void *d, int c, unsigned n);
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int StarRec_PAL_MsgQueueReceive(void *q, struct DdMsg **msg) __asm__("FUN_08047adc");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int sDeviceData_DeleteMsgQueueData(struct DD *m, struct DdMsg **pp) __asm__("FUN_0807b8e4");
int sDeviceData_ClearMsgQueue(struct DD *m) __asm__("FUN_0807b964");
int sDeviceData_DataAccessGetPhonebooks(struct DD *m, int service) __asm__("FUN_0807bbc4");
int DeviceData_GetBreakDownload(struct DD *m) __asm__("FUN_0807be2c");
int sDeviceData_FlowControl(struct DD *m, unsigned int level) __asm__("FUN_0807f160");
int sDD_RemoveFirstEntryMayBe(struct DD *m, int phone) __asm__("FUN_080804d0");
int DD_DAOpen_Call(struct DD *m, const char *pCommInstName, int handle, const char *pService,
    const char *pVcardFormat) __asm__("FUN_080852ec");
int DD_DAClose_Call(struct DD *m) __asm__("FUN_080855c0");
int DD_DASetEventDestination_Call(struct DD *m) __asm__("FUN_080858e8");
int DD_DASelectModel_Call(struct DD *m, void *pPhoneModelData) __asm__("FUN_08085d5c");
int DD_DAPhoneBookCancel_Call(struct DD *m) __asm__("FUN_080868c0");
int DD_BssPbapOpen_Call(struct DD *p, int *pSvcHandle) __asm__("FUN_08086fb8");
int DD_BssPbapClose_Call(struct DD *p, int handle) __asm__("FUN_08087118");
int DD_BssPbapConnect_Call(struct DD *p, int handle, const char *address) __asm__("FUN_08087278");
int DD_BssPbapDisconnect_Call(struct DD *p, int handle, const char *address) __asm__("FUN_08087420");
int DeviceData_FromPhoneResult(int r) __asm__("FUN_08089c34");
int DeviceData_DAReadPhoneBook_AsyncCall(struct DD *m, int type) __asm__("FUN_0808bb08");
int DeviceData_InsertExtendedData(struct DD *m, void *entry, int type, int phone, int *inserted)
    __asm__("FUN_0808fe34");

extern const char str_servicePbap[] __asm__("s_082889b8");
extern const char msg_break[] __asm__("s_0828e7a4");
extern const char msg_try21[] __asm__("s_0828e7dc");
extern const char msg_try[] __asm__("s_0828e814");
extern const char msg_unsupported[] __asm__("s_0828e848");
extern const char msg_pbapOpenFailed[] __asm__("s_0828e8a4");
extern const char msg_authFailed[] __asm__("s_0828e8f0");
extern const char msg_connectFailed[] __asm__("s_0828e958");
extern const char msg_setEventDestFailed[] __asm__("s_0828e9b4");
extern const char str_format21[] __asm__("s_0828ea0c");
extern const char str_format30[] __asm__("s_0828ea1c");
extern const char str_bssPbap[] __asm__("s_0828ea2c");
extern const char msg_daOpenFailed[] __asm__("s_0828ea38");
extern const char msg_selectModelFailed[] __asm__("s_0828ea88");
extern const char msg_readPhoneBookFailed[] __asm__("s_0828ead8");
extern const char msg_getStatusFailed[] __asm__("s_0828eb30");
extern const char fmt_timeoutIn[] __asm__("s_0828eb7c");
extern const char msg_timeout[] __asm__("s_0828eba0");
extern const char msg_receiveFailed[] __asm__("s_0828ebd8");
extern const char msg_invalidEntry[] __asm__("s_0828ec24");

int sDeviceData_DownloadViaPBAP(struct DD *m, int version, int type, int phone) __asm__("FUN_08080e18");

int sDeviceData_DownloadViaPBAP(struct DD *const m, const int version, const int type, const int phone)
{
    struct MsgQueueStatus st;
    struct DdMsg *msg;
    int inserted;
    unsigned int timeout;
    int pbapOpened;
    int connected;
    int reading;
    int ret;
    int state;

    ret = 5;
    memset(&st, 0, sizeof(st));
    timeout = 0;
    msg = 0;
    pbapOpened = 0;
    connected = 0;
    reading = 0;
    {
        char address[18] = "";
        char text[64];

        inserted = 0;
        state = 1;
        if (m != 0) {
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
                    if (version == 7)
                        CDispatcher_SendInfo2Router(m->owner, msg_try21);
                    else
                        CDispatcher_SendInfo2Router(m->owner, msg_try);
                    state = 2;
                    m->pbapHandle = -1;
                    break;
                case 2:
                    state = 3;
                    if (m->pbap.unrestricted == 0 && sDeviceData_DataAccessGetPhonebooks(m, 6) != 1) {
                        ret = 2;
                        state = 0;
                    }
                    break;
                case 3:
                    state = 4;
                    if (m->pbap.storage[type] == 0) {
                        CDispatcher_SendInfo2Router(m->owner, msg_unsupported);
                        state = 0;
                        ret = 2;
                    }
                    break;
                case 4:
                    if (DD_BssPbapOpen_Call(m, &m->pbapHandle) != 0) {
                        state = 0;
                        CDispatcher_SendError2Router(m->owner, msg_pbapOpenFailed);
                    } else {
                        pbapOpened = -1;
                        state = 5;
                    }
                    break;
                case 5:
                    if (StarRec_PAL_strlen(m->pbapAddress) != 0)
                        StarRec_PAL_strcpy(address, m->pbapAddress);
                    else
                        StarRec_PAL_strcpy(address, m->address);
                    switch (DD_BssPbapConnect_Call(m, m->pbapHandle, address)) {
                    case 1:
                        m->flags |= 1;
                        state = 6;
                        connected = -1;
                        break;
                    case 9:
                        ret = 9;
                        state = 17;
                        CDispatcher_SendInfo2Router(m->owner, msg_authFailed);
                        break;
                    default:
                        ret = 3;
                        state = 17;
                        CDispatcher_SendInfo2Router(m->owner, msg_connectFailed);
                        break;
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
                    if (DD_DAOpen_Call(m, str_bssPbap, m->pbapHandle, str_servicePbap,
                            version == 7 ? str_format21 : str_format30) != 0) {
                        state = 17;
                        CDispatcher_SendError2Router(m->owner, msg_daOpenFailed);
                    } else
                        state = 8;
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
                    if (DeviceData_DAReadPhoneBook_AsyncCall(m, type) != 0) {
                        state = 17;
                        CDispatcher_SendError2Router(m->owner, msg_readPhoneBookFailed);
                    } else {
                        reading = -1;
                        state = 10;
                    }
                    break;
                case 10:
                    timeout = m->pbapTimeout * 1000 / 200;
                    state = 12;
                    break;
                case 12:
                    if (MsgQueue_GetStatus(m->msgQueue, &st) != 0) {
                        state = 17;
                        CDispatcher_SendError2Router(m->owner, msg_getStatusFailed);
                    } else {
                        state = 13;
                        if (st.count > 0) {
                            state = 17;
                            if (sDeviceData_FlowControl(m, st.count) == 1)
                                state = 14;
                        }
                    }
                    break;
                case 13:
                    StarRec_PAL_msleep(200);
                    if (--timeout != 0) {
                        if (timeout * 200 % 1000 == 0) {
                            StarRec_PAL_sprintf(text, fmt_timeoutIn, timeout * 200 / 1000);
                            CDispatcher_SendInfo2Router(m->owner, text);
                        }
                        state = 12;
                    } else {
                        CDispatcher_SendError2Router(m->owner, msg_timeout);
                        state = 17;
                        ret = 11;
                    }
                    break;
                case 14:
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
                            ret = 1;
                            reading = 0;
                            state = 16;
                            if (msg->result != 1) {
                                ret = DeviceData_FromPhoneResult(msg->result);
                                state = 17;
                            }
                            break;
                        case 2:
                            connected = 0;
                            ret = 6;
                            state = 17;
                            break;
                        case 3:
                            state = 15;
                            break;
                        default:
                            state = 17;
                            break;
                        }
                    }
                    break;
                case 15:
                    if (msg == 0) {
                        state = 17;
                        CDispatcher_SendError2Router(m->owner, msg_invalidEntry);
                    } else {
                        switch ((unsigned int)DeviceData_InsertExtendedData(m, &msg->result, type, phone, &inserted)) {
                        case 1:
                            state = 10;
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
                    }
                    break;
                case 16:
                    if ((unsigned int)type <= 1)
                        ret = sDD_RemoveFirstEntryMayBe(m, phone);
                    state = 17;
                    break;
                case 17:
                    if (reading != 0)
                        DD_DAPhoneBookCancel_Call(m);
                    DD_DAClose_Call(m);
                    if (connected != 0)
                        DD_BssPbapDisconnect_Call(m, m->pbapHandle, m->address);
                    if (pbapOpened != 0) {
                        DD_BssPbapClose_Call(m, m->pbapHandle);
                        m->pbapHandle = -1;
                    }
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
    }
    return ret;
}
