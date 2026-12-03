/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DdSyncmlSupport {
    int storage[12];
    int unrestricted;
};

struct DD_CallIndicator {
    int active;
    int changed;
};

struct DD {
    void *owner;
    char pad004[0x24 - 0x004];
    void *shm;
    char pad028[0x8c - 0x028];
    unsigned int flags;
    char address[0xa4 - 0x90];
    char phoneVendor[0xc4 - 0xa4];
    char phoneModel[0xec - 0xc4];
    void *msgQueue;
    char pad0f0[0x460 - 0x0f0];
    struct DdSyncmlSupport syncml;
    char pad494[0x638 - 0x494];
    int downloadTimeout;
    char pad63c[0x6b4 - 0x63c];
    unsigned int syncmlRetries;
    unsigned int syncmlWaits;
    char pad6bc[0x730 - 0x6bc];
    unsigned int syncmlTimeout;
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

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int StarRec_PAL_MsgQueueReceive(void *q, struct DdMsg **msg) __asm__("FUN_08047adc");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int SharedMemAccess_Set(void *shm, struct DD_CallIndicator *value) __asm__("FUN_0805c884");
int SharedMemAccess_Get(void *shm, struct DD_CallIndicator *value) __asm__("FUN_0805c8e8");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int sDeviceData_DeleteMsgQueueData(struct DD *m, struct DdMsg **pp) __asm__("FUN_0807b8e4");
int sDeviceData_ClearMsgQueue(struct DD *m) __asm__("FUN_0807b964");
int sDeviceData_DataAccessGetPhonebooks(struct DD *m, int service) __asm__("FUN_0807bbc4");
int DeviceData_GetBreakDownload(struct DD *m) __asm__("FUN_0807be2c");
int sDeviceData_FlowControl(struct DD *m, unsigned int level) __asm__("FUN_0807f160");
int sDeviceData_InspectService(struct DD *m, const char *service) __asm__("FUN_0807fb58");
int DD_DAOpen_Call(struct DD *m, const char *pCommInstName, int handle, const char *pService,
    const char *pVcardFormat) __asm__("FUN_080852ec");
int DD_DAClose_Call(struct DD *m) __asm__("FUN_080855c0");
int DD_DASetEventDestination_Call(struct DD *m) __asm__("FUN_080858e8");
int DD_DASelectModel_Call(struct DD *m, void *pPhoneModelData) __asm__("FUN_08085d5c");
int DD_DAGetSystemStatus_Call(struct DD *m, int *pStatus) __asm__("FUN_08086de0");
int DeviceData_DASynchronize_AsyncCall(struct DD *m, int type, int *pCallId) __asm__("FUN_0808c6a4");
int DeviceData_DASynchronize_Abort(struct DD *m, int callId) __asm__("FUN_0808c850");
int DeviceData_InsertExtendedData(struct DD *m, void *entry, int type, int phone, int *inserted)
    __asm__("FUN_0808fe34");

extern const char str_serviceSyncml[] __asm__("s_082889cc");
extern const char str_formatNone[] __asm__("s_0828cc78");
extern const char str_vendorSonyEricsson[] __asm__("s_0828d5ec");
extern const char str_modelK750i[] __asm__("s_0828d608");
extern const char msg_notOpen[] __asm__("s_0828d628");
extern const char msg_breakMultiple[] __asm__("s_0828d674");
extern const char msg_ciGetFailed[] __asm__("s_0828d6b8");
extern const char msg_ciSetFailed[] __asm__("s_0828d708");
extern const char msg_break[] __asm__("s_0828d758");
extern const char msg_try[] __asm__("s_0828d794");
extern const char str_syncmlClient[] __asm__("s_0828d7c8");
extern const char str_fbusRfcomm[] __asm__("s_0828d7d8");
extern const char msg_ignoreSyncml[] __asm__("s_0828d7e4");
extern const char msg_syncmlUnsupported[] __asm__("s_0828d84c");
extern const char msg_unsupported[] __asm__("s_0828d894");
extern const char msg_setEventDestFailed[] __asm__("s_0828d8f4");
extern const char str_bssSyncml[] __asm__("s_0828d94c");
extern const char msg_daOpenFailed[] __asm__("s_0828d958");
extern const char msg_selectModelFailed[] __asm__("s_0828d9a8");
extern const char msg_synchronizeFailed[] __asm__("s_0828d9f8");
extern const char msg_getStatusFailed[] __asm__("s_0828da54");
extern const char msg_noResponse[] __asm__("s_0828daa0");
extern const char msg_retryTimer[] __asm__("s_0828db00");
extern const char msg_timeout[] __asm__("s_0828db40");
extern const char msg_receiveFailed[] __asm__("s_0828db74");
extern const char msg_invalidEntry[] __asm__("s_0828dbc4");
extern const char msg_shmGetFailed[] __asm__("s_0828dc04");
extern const char msg_ciStatusFailed[] __asm__("s_0828dc54");

int sDeviceData_DownloadViaSyncMLMultiple(struct DD *m, int type, int phone) __asm__("FUN_0807fc30");

static void sDeviceData_CallIndicator_Init(struct DD *const m)
{
    struct DD_CallIndicator ci;

    if (m != 0 && m->shm != 0) {
        if (SharedMemAccess_Get(m->shm, &ci) != 0)
            CDispatcher_SendError2Router(m->owner, msg_ciGetFailed);
        ci.changed = ci.active;
        if (SharedMemAccess_Set(m->shm, &ci) != 0)
            CDispatcher_SendError2Router(m->owner, msg_ciSetFailed);
    }
}

static int sDeviceData_DownloadViaSyncML(struct DD *const m, const int type, const int phone)
{
    struct MsgQueueStatus st;
    int callId;
    int sysStatus;
    struct DdMsg *msg;
    int inserted;
    void *values;
    int cancelled;
    int timeout;
    int first;
    int syncing;
    int ret;
    int state;

    syncing = 0;
    cancelled = 0;
    ret = 5;
    memset(&st, 0, sizeof(st));
    msg = 0;
    values = 0;
    timeout = 0;
    callId = 0;
    inserted = 0;
    first = 1;
    state = 1;
    if (m != 0) {
        do {
            switch (DeviceData_GetControlMode(m)) {
            case 0:
                if (cancelled == 0) {
                    cancelled = -1;
                    state = 15;
                }
                break;
            case 1:
                if (cancelled == 0) {
                    cancelled = -1;
                    state = 15;
                }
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
            if (cancelled == 0 && DeviceData_GetBreakDownload(m) == 1) {
                cancelled = -1;
                ret = 6;
                state = 15;
                CDispatcher_SendInfo2Router(m->owner, msg_break);
            }
            switch (state) {
            case 1:
                CDispatcher_SendInfo2Router(m->owner, msg_try);
                state = 3;
                break;
            case 3:
                switch (sDeviceData_InspectService(m, str_syncmlClient)) {
                case 1:
                    state = 2;
                    if (sDeviceData_InspectService(m, str_fbusRfcomm) == 1) {
                        state = 0;
                        ret = 2;
                        CDispatcher_SendInfo2Router(m->owner, msg_ignoreSyncml);
                    }
                    break;
                case 2:
                    CDispatcher_SendInfo2Router(m->owner, msg_syncmlUnsupported);
                    state = 0;
                    ret = 2;
                    break;
                case 0:
                case 3:
                    state = 2;
                    break;
                }
                break;
            case 2:
                state = 5;
                if (m->syncml.unrestricted == 0 && sDeviceData_DataAccessGetPhonebooks(m, 8) != 1) {
                    ret = 2;
                    state = 0;
                }
                break;
            case 5:
                state = 4;
                if (m->syncml.storage[type] == 0) {
                    CDispatcher_SendInfo2Router(m->owner, msg_unsupported);
                    state = 0;
                    ret = 2;
                }
                break;
            case 4:
                state = 6;
                if (DD_DASetEventDestination_Call(m) != 0) {
                    state = 16;
                    CDispatcher_SendError2Router(m->owner, msg_setEventDestFailed);
                }
                break;
            case 6:
                state = 7;
                if (DD_DAOpen_Call(m, str_bssSyncml, -1, str_serviceSyncml, str_formatNone) != 0) {
                    state = 16;
                    CDispatcher_SendError2Router(m->owner, msg_daOpenFailed);
                }
                break;
            case 7:
                state = 8;
                if (DD_DASelectModel_Call(m, m->phoneVendor) != 0) {
                    ret = 3;
                    state = 16;
                    CDispatcher_SendError2Router(m->owner, msg_selectModelFailed);
                }
                break;
            case 8:
                m->flags |= 1;
                if (DeviceData_DASynchronize_AsyncCall(m, type, &callId) != 0) {
                    state = 16;
                    CDispatcher_SendError2Router(m->owner, msg_synchronizeFailed);
                } else {
                    syncing = -1;
                    state = 9;
                }
                break;
            case 9:
                if (first != 0)
                    timeout = m->syncmlTimeout * 1000 / 200;
                else
                    timeout = m->downloadTimeout;
                state = 11;
                break;
            case 11:
                if (MsgQueue_GetStatus(m->msgQueue, &st) != 0) {
                    state = 16;
                    CDispatcher_SendError2Router(m->owner, msg_getStatusFailed);
                } else {
                    state = 12;
                    if (st.count > 0) {
                        state = 16;
                        if (sDeviceData_FlowControl(m, st.count) == 1)
                            state = 13;
                    }
                }
                break;
            case 12:
                StarRec_PAL_msleep(200);
                state = 11;
                if (--timeout == 0) {
                    if (first != 0) {
                        ret = 11;
                        CDispatcher_SendError2Router(m->owner, msg_noResponse);
                        state = 15;
                    } else {
                        sysStatus = first;
                        if (DD_DAGetSystemStatus_Call(m, &sysStatus) != 1 && sysStatus == 2) {
                            state = 9;
                            CDispatcher_SendInfo2Router(m->owner, msg_retryTimer);
                        } else {
                            CDispatcher_SendError2Router(m->owner, msg_timeout);
                            state = 16;
                            ret = 11;
                        }
                    }
                }
                break;
            case 13:
                sDeviceData_DeleteMsgQueueData(m, &msg);
                if (StarRec_PAL_MsgQueueReceive(m->msgQueue, &msg) != 0) {
                    state = 16;
                    CDispatcher_SendError2Router(m->owner, msg_receiveFailed);
                } else if (msg == 0)
                    goto invalidEntry;
                else {
                    switch (msg->type) {
                    case 5:
                        if (msg->result == 6) {
                            if (syncing == 0) {
                                if (ret != 7 && ret != 10)
                                    ret = 2;
                            }
                        } else if (syncing == -1) {
                            if (ret != 7 && ret != 10)
                                ret = msg->result;
                        }
                        m->flags &= ~1;
                        syncing = 0;
                        state = 16;
                        break;
                    case 3:
                        first = 0;
                        if (syncing == 0)
                            state = 9;
                        else
                            state = 14;
                        break;
                    default:
                        state = 16;
                        break;
                    }
                }
                break;
            case 14:
                if (msg == 0) {
invalidEntry:
                    state = 16;
                    CDispatcher_SendError2Router(m->owner, msg_invalidEntry);
                } else {
                    switch ((unsigned int)DeviceData_InsertExtendedData(m, &msg->result, type, phone, &inserted)) {
                    case 1:
                        state = 9;
                        break;
                    case 7:
                        state = 9;
                        if (syncing == -1) {
                            ret = 7;
                            state = 15;
                        }
                        break;
                    case 10:
                        state = 9;
                        if (syncing == -1) {
                            ret = 10;
                            state = 15;
                        }
                        break;
                    default:
                        state = 16;
                        break;
                    }
                }
                break;
            case 15:
                state = 16;
                if (syncing == -1 && DeviceData_DASynchronize_Abort(m, callId) == 0)
                    syncing = 0;
                break;
            case 16:
                DD_DAClose_Call(m);
                state = 0;
                break;
            default:
                state = 0;
                break;
            }
        } while (state != 0);
        m->flags &= ~1;
        sDeviceData_DeleteMsgQueueData(m, &msg);
        if (values != 0)
            GCFStrArray_DeInit(&values);
        sDeviceData_ClearMsgQueue(m);
    }
    return ret;
}

int sDeviceData_DownloadViaSyncMLMultiple(struct DD *const m, const int type, const int phone)
{
    struct DD_CallIndicator ci;
    unsigned int retries;
    unsigned int waits;
    int k750Count;
    int k750;
    unsigned int state;
    int ret;

    ret = 1;
    retries = 0;
    waits = 0;
    k750Count = 0;
    k750 = 0;
    state = 0;
    if (m == 0)
        ret = 5;
    else {
        ci.changed = 0;
        ci.active = 0;
        if (StarRec_PAL_strcmp(m->phoneVendor, str_vendorSonyEricsson) == 0
            && StarRec_PAL_strcmp(m->phoneModel, str_modelK750i) == 0) {
            k750 = 1;
            k750Count = 1500;
        }
        while (state != 3) {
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
                    sDeviceData_CallIndicator_Init(m);
                    ret = sDeviceData_DownloadViaSyncML(m, type, phone);
                    switch (ret) {
                    case 1:
                        state = 3;
                        break;
                    case 2:
                        if (SharedMemAccess_Get(m->shm, &ci) != 0) {
                            state = 3;
                            CDispatcher_SendError2Router(m->owner, msg_shmGetFailed);
                        } else if (k750 == 1)
                            state = 1;
                        else
                            state = 3;
                        break;
                    case 4:
                        state = 3;
                        break;
                    case 5:
                        state = 3;
                        break;
                    case 6:
                        state = 3;
                        break;
                    case 3:
                    default:
                        state = 3;
                        break;
                    }
                    break;
                case 1:
                    state = 3;
                    if (retries++ < m->syncmlRetries) {
                        waits = 0;
                        state = 2;
                    }
                    break;
                case 2:
                    if (SharedMemAccess_Get(m->shm, &ci) != 0) {
                        state = 3;
                        CDispatcher_SendError2Router(m->owner, msg_ciStatusFailed);
                    } else {
                        state = 3;
                        if (ci.changed == 1) {
                            if (ci.active == 1) {
                                StarRec_PAL_msleep(200);
                                state = 2;
                                waits = 0;
                                if (--k750Count == -1)
                                    state = 3;
                            } else {
                                if (waits++ < m->syncmlWaits) {
                                    StarRec_PAL_msleep(200);
                                    state = 2;
                                } else
                                    state = 0;
                            }
                        } else if (waits++ < m->syncmlWaits) {
                            StarRec_PAL_msleep(200);
                            state = 2;
                        }
                    }
                    break;
                case 3:
                    break;
                default:
                    state = 3;
                    ret = 5;
                    break;
                }
            }
        }
    }
    return ret;
}
