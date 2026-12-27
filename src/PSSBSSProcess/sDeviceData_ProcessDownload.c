/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad004[0x028 - 0x004];
    void *db;
    char pad02c[0x08c - 0x02c];
    unsigned int flags;
    char address[0x0a4 - 0x090];
    char phoneModelData[0x0e8 - 0x0a4];
    unsigned int numServices;
    void *msgQueue;
    char pad0f0[0x414 - 0x0f0];
    int callState;
    char pad418[0x42c - 0x418];
    int pbPhone[12];
    int pbPhoneUnrestricted;
    char pad460[0x564 - 0x460];
    int irmcStorage[12];
    int irmcUnrestricted;
    char pad598[0x638 - 0x598];
    unsigned int evtTimeout;
    int atBlockSize;
    char pad640[0x688 - 0x640];
    int *services;
    char pad68c[0x694 - 0x68c];
    unsigned int propRetries;
    unsigned int propWaits;
    unsigned int entryRetries;
    unsigned int entryWaits;
    unsigned int irmcRetries;
    unsigned int irmcWaits;
    char pad6ac[0x6bc - 0x6ac];
    unsigned int evtRetries;
    unsigned int evtWaits;
    char pad6c4[0x6ec - 0x6c4];
    int background;
    char pad6f0[0x738 - 0x6f0];
    unsigned int irmcTimeout;
    unsigned int pbftpTimeout;
    unsigned int pbapTimeout;
};

struct PbProperty {
    int used;
    int total;
    int first;
    int last;
    int numberLength;
    int nameLength;
};

struct DdPbEntry {
    char data[0xd0];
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
int DD_DAOpen_Call(struct DD *m, const char *pCommInstName, int handle, const char *pService,
    const char *pVcardFormat) __asm__("FUN_080852ec");
int DD_DAClose_Call(struct DD *m) __asm__("FUN_080855c0");
int DD_DAConnect_Call(struct DD *m) __asm__("FUN_08085754");
int DD_DASetEventDestination_Call(struct DD *m) __asm__("FUN_080858e8");
int DD_DASelectModel_Call(struct DD *m, void *pPhoneModelData) __asm__("FUN_08085d5c");
int DD_DADisconnect_Call(struct DD *m) __asm__("FUN_08086004");
int DD_DAPhoneBookCancel_Call(struct DD *m) __asm__("FUN_080868c0");
int DeviceData_FromPhoneResult(int r) __asm__("FUN_08089c34");
int DeviceData_DAReadPhoneBook_AsyncCall(struct DD *m, int type) __asm__("FUN_0808bb08");
int DeviceData_InsertExtendedData(struct DD *m, void *entry, int type, int phone, int *inserted)
    __asm__("FUN_0808fe34");

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int itostr(int value, char **out);
int ObjectAccessCore_SQLExecute(void *db, const char *sql, char ***result, int *nrow, int *ncol) __asm__("FUN_0807a354");
int ObjectAccessCore_SQLFree(void *db, char **table) __asm__("FUN_0807a40c");
int DeviceData_IsValidAddress(const char *addr) __asm__("FUN_0807b89c");
int sDeviceData_PhoneGetPhonebooks(struct DD *m) __asm__("FUN_0807bcd0");
int sDeviceData_DevicePropertyAdd(struct DD *m, int deviceId, const char *name, const char *value, int simuCS)
    __asm__("FUN_0807cf84");
int sDeviceData_DownloadViaFBUSMultiple(struct DD *m, int mode, int type, int phone) __asm__("FUN_0807f204");
int sDeviceData_DownloadViaSyncMLMultiple(struct DD *m, int type, int phone) __asm__("FUN_0807fc30");
int sDeviceData_DownloadViaPBFTPMultiple(struct DD *m, int type, int phone) __asm__("FUN_080807f8");
int sDeviceData_DownloadViaPBAP(struct DD *m, int version, int type, int phone) __asm__("FUN_08080e18");
int DD_PhoneReadPhonebookProperty_Call(struct DD *m, int storage, void *pProperties, int *pResult)
    __asm__("FUN_08083d70");
int DD_PhoneReadPhonebookEntry_Call(struct DD *m, int storage, int first, int last, void **ppDDEntries,
                                    long *pNumOfEntries, int *pPhoneResult) __asm__("FUN_0808437c");
int DD_BssIrmcOpen_Call(struct DD *p, int *pSvcHandle) __asm__("FUN_08084d04");
int DD_BssIrmcClose_Call(struct DD *p, int handle) __asm__("FUN_08084e64");
int DD_BssIrmcConnect_Call(struct DD *p, int handle, const char *address) __asm__("FUN_08084fc4");
int DD_BssIrmcDisconnect_Call(struct DD *p, int handle, const char *address) __asm__("FUN_08085150");
int DD_PhoneDownloadDeviceData_Call(struct DD *m, int storage) __asm__("FUN_0808b7a8");
int sDeviceData_InsertBasicData(struct DD *m, int storage, struct DdPbEntry *entry, int phone) __asm__("FUN_0808dfb8");

extern const char str_serviceIrmc[] __asm__("s_08288978");
extern const char str_empty[] __asm__("d_08288af3+1");
extern const char str_formatNone[] __asm__("s_0828cc78");
extern const char str_vendorSonyEricsson[] __asm__("s_0828d5ec");
extern const char msg_invalidResults[] __asm__("s_0828ec60");
extern const char msg_notOpen[] __asm__("s_0828eca8");
extern const char msg_break[] __asm__("s_0828ece8");
extern const char msg_atTry[] __asm__("s_0828ed20");
extern const char msg_atAbort[] __asm__("s_0828ed50");
extern const char msg_atBreak[] __asm__("s_0828ed80");
extern const char msg_atUnsupported[] __asm__("s_0828edb8");
extern const char msg_atSonyEricsson[] __asm__("s_0828edf0");
extern const char str_vendorSamsung[] __asm__("s_0828ee40");
extern const char msg_atSamsung[] __asm__("s_0828ee58");
extern const char msg_propNotOpen[] __asm__("s_0828eea8");
extern const char msg_propBreak[] __asm__("s_0828eef4");
extern const char fmt_propRetry[] __asm__("s_0828ef38");
extern const char msg_itostrFirst[] __asm__("s_0828ef84");
extern const char str_storageFirst[] __asm__("s_0828efdc");
extern const char msg_addFirst[] __asm__("s_0828eff0");
extern const char msg_itostrLast[] __asm__("s_0828f060");
extern const char str_storageLast[] __asm__("s_0828f0b8");
extern const char msg_addLast[] __asm__("s_0828f0cc");
extern const char msg_itostrUsed[] __asm__("s_0828f13c");
extern const char str_storageUsed[] __asm__("s_0828f18c");
extern const char msg_addUsed[] __asm__("s_0828f19c");
extern const char msg_itostrTotal[] __asm__("s_0828f204");
extern const char str_storageTotal[] __asm__("s_0828f258");
extern const char msg_addTotal[] __asm__("s_0828f268");
extern const char msg_itostrNameLength[] __asm__("s_0828f2d0");
extern const char str_storageNameLength[] __asm__("s_0828f328");
extern const char msg_addNameLength[] __asm__("s_0828f33c");
extern const char msg_itostrNumberLength[] __asm__("s_0828f3ac");
extern const char str_storageNumberLength[] __asm__("s_0828f408");
extern const char msg_addNumberLength[] __asm__("s_0828f420");
extern const char msg_entryNotOpen[] __asm__("s_0828f490");
extern const char msg_entryBreak[] __asm__("s_0828f4d8");
extern const char fmt_entryRetry[] __asm__("s_0828f518");
extern const char msg_evtNotOpen[] __asm__("s_0828f560");
extern const char msg_evtBreak[] __asm__("s_0828f5a8");
extern const char msg_evtTry[] __asm__("s_0828f5ec");
extern const char msg_evtAbort[] __asm__("s_0828f620");
extern const char msg_evtGetStatusFailed[] __asm__("s_0828f664");
extern const char msg_evtTimeout[] __asm__("s_0828f6b4");
extern const char msg_evtReceiveFailed[] __asm__("s_0828f6e8");
extern const char msg_evtInvalidEntry[] __asm__("s_0828f738");
extern const char fmt_evtRetry[] __asm__("s_0828f778");
extern const char msg_irmcNotOpen[] __asm__("s_0828f7b8");
extern const char msg_irmcBreakMultiple[] __asm__("s_0828f800");
extern const char msg_irmcBreak[] __asm__("s_0828f840");
extern const char msg_irmcTry[] __asm__("s_0828f878");
extern const char msg_irmcUnsupported[] __asm__("s_0828f8ac");
extern const char msg_irmcOpenFailed[] __asm__("s_0828f908");
extern const char msg_irmcConnectFailed[] __asm__("s_0828f954");
extern const char msg_irmcSetEventDestFailed[] __asm__("s_0828f9a4");
extern const char str_bssIrmc[] __asm__("s_0828f9fc");
extern const char msg_irmcDaOpenFailed[] __asm__("s_0828fa08");
extern const char msg_irmcSelectModelFailed[] __asm__("s_0828fa58");
extern const char msg_irmcDaConnectFailed[] __asm__("s_0828faa8");
extern const char msg_irmcReadPhoneBookFailed[] __asm__("s_0828fafc");
extern const char msg_irmcGetStatusFailed[] __asm__("s_0828fb54");
extern const char fmt_irmcTimeoutIn[] __asm__("s_0828fba0");
extern const char msg_irmcTimeout[] __asm__("s_0828fbc4");
extern const char msg_irmcReceiveFailed[] __asm__("s_0828fbfc");
extern const char msg_irmcInvalidEntry[] __asm__("s_0828fc48");
extern const char msg_irmcRetryDownload[] __asm__("s_0828fc84");
extern const char str_vendorNokia[] __asm__("s_0828fcc0");
extern const char msg_noteNokia[] __asm__("s_0828fcd4");
extern const char msg_invalidService[] __asm__("s_0828fd60");
extern const char str_crlf[] __asm__("s_0828fd95");
extern const char fmt_deleteObjects[] __asm__("s_0828fdd8");
extern const char msg_sqlFailed[] __asm__("s_0828fe04");

int sDeviceData_ProcessDownload(struct DD *m, int type, int phone, int *results) __asm__("FUN_08081380");

static int sDeviceData_PhoneReadPhonebookProperty(struct DD *const m, const int type, struct PbProperty *const prop, unsigned int maxRetries)
{
    unsigned int retries;
    unsigned int waits;
    unsigned int state;
    int ret;
    int phoneResult;

    phoneResult = 5;
    ret = 1;
    retries = 0;
    waits = 0;
    state = 0;
    do {
        if (DeviceData_GetControlMode(m) != 2) {
            state = 3;
            ret = 6;
            CDispatcher_SendError2Router(m->owner, msg_propNotOpen);
        } else if (DeviceData_GetBreakDownload(m) == 1) {
            ret = 6;
            state = 3;
            CDispatcher_SendError2Router(m->owner, msg_propBreak);
        } else {
            switch (state) {
            case 0:
                if (DD_PhoneReadPhonebookProperty_Call(m, type, prop, &phoneResult) != 0)
                    state = 1;
                else {
                    ret = DeviceData_FromPhoneResult(phoneResult);
                    switch (ret) {
                    case 1:
                    case 2:
                    case 4:
                    case 5:
                    case 6:
                        state = 3;
                        break;
                    case 0:
                    case 3:
                        state = 1;
                        break;
                    }
                }
                break;
            case 1:
                state = 3;
                if (retries++ < maxRetries) {
                    char buf[256];

                    *buf = str_empty[0];
                    memset(buf + 1, 0, sizeof(buf) - 1);
                    state = 2;
                    StarRec_PAL_sprintf(buf, fmt_propRetry, m->propWaits * 200);
                    waits = 0;
                    CDispatcher_SendInfo2Router(m->owner, buf);
                }
                break;
            case 2:
                if (waits++ < m->propWaits)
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
    return ret;
}

static int sDeviceData_AddStorageProperties(struct DD *const m, const int deviceId, const struct PbProperty *prop)
{
    char *str;
    int ret;

    ret = 1;
    str = 0;
    if (itostr(prop->first, &str) == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_itostrFirst);
    } else {
        ret = sDeviceData_DevicePropertyAdd(m, deviceId, str_storageFirst, str, 0);
        if (ret != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addFirst);
        }
        StarRec_PAL_MemFree(str);
        str = 0;
    }
    if (ret == 1) {
        if (itostr(prop->last, &str) == 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_itostrLast);
        } else {
            ret = sDeviceData_DevicePropertyAdd(m, deviceId, str_storageLast, str, 0);
            if (ret != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addLast);
            }
            StarRec_PAL_MemFree(str);
            str = 0;
        }
    }
    if (ret == 1) {
        if (itostr(prop->used, &str) == 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_itostrUsed);
        } else {
            ret = sDeviceData_DevicePropertyAdd(m, deviceId, str_storageUsed, str, 0);
            if (ret != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addUsed);
            }
            StarRec_PAL_MemFree(str);
            str = 0;
        }
    }
    if (ret == 1) {
        if (itostr(prop->total, &str) == 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_itostrTotal);
        } else {
            ret = sDeviceData_DevicePropertyAdd(m, deviceId, str_storageTotal, str, 0);
            if (ret != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addTotal);
            }
            StarRec_PAL_MemFree(str);
            str = 0;
        }
    }
    if (ret == 1) {
        if (itostr(prop->nameLength, &str) == 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_itostrNameLength);
        } else {
            ret = sDeviceData_DevicePropertyAdd(m, deviceId, str_storageNameLength, str, 0);
            if (ret != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addNameLength);
            }
            StarRec_PAL_MemFree(str);
            str = 0;
        }
    }
    if (ret == 1) {
        if (itostr(prop->numberLength, &str) == 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_itostrNumberLength);
        } else {
            ret = sDeviceData_DevicePropertyAdd(m, deviceId, str_storageNumberLength, str, 0);
            if (ret != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addNumberLength);
            }
            StarRec_PAL_MemFree(str);
            str = 0;
        }
    }
    return ret;
}

static int sDeviceData_PhoneReadPhonebookEntry(struct DD *const m, const int type, int first, int last,
    struct DdPbEntry **const entries, long *const count)
{
    unsigned int retries;
    unsigned int waits;
    unsigned int state;
    int ret;
    int phoneResult;

    phoneResult = 5;
    ret = 1;
    retries = 0;
    waits = 0;
    state = 0;
    do {
        if (DeviceData_GetControlMode(m) != 2) {
            state = 3;
            ret = 6;
            CDispatcher_SendError2Router(m->owner, msg_entryNotOpen);
        } else if (DeviceData_GetBreakDownload(m) == 1) {
            ret = 6;
            state = 3;
            CDispatcher_SendError2Router(m->owner, msg_entryBreak);
        } else {
            switch (state) {
            case 0:
                if (DD_PhoneReadPhonebookEntry_Call(m, type, first, last, (void **)entries, count, &phoneResult) != 0)
                    state = 1;
                else {
                    ret = DeviceData_FromPhoneResult(phoneResult);
                    switch (ret) {
                    case 1:
                    case 2:
                    case 4:
                    case 6:
                        state = 3;
                        break;
                    case 0:
                    case 3:
                    case 5:
                        state = 1;
                        break;
                    }
                }
                break;
            case 1:
                state = 3;
                if (retries++ < m->entryRetries) {
                    char buf[256];

                    *buf = str_empty[0];
                    memset(buf + 1, 0, sizeof(buf) - 1);
                    state = 2;
                    StarRec_PAL_sprintf(buf, fmt_entryRetry, m->entryWaits * 200);
                    waits = 0;
                    CDispatcher_SendInfo2Router(m->owner, buf);
                }
                break;
            case 2:
                if (waits++ < m->entryWaits)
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
    return ret;
}

static int sDeviceData_DownloadViaAT(struct DD *const m, const int type, const int phone)
{
    struct PbProperty prop;
    struct DdPbEntry *entries;
    long count;
    int first;
    int last;
    int index;
    int total;
    int blockSize;
    int ret;
    int state;

    ret = 5;
    state = 1;
    entries = 0;
    count = 0;
    first = 0;
    index = 0;
    total = 0;
    blockSize = 0;
    memset(&prop, 0, sizeof(prop));
    if (m == 0)
        ret = 4;
    else {
        CDispatcher_SendInfo2Router(m->owner, msg_atTry);
        do {
            if (DeviceData_GetControlMode(m) != 2) {
                ret = 6;
                state = 0;
                CDispatcher_SendInfo2Router(m->owner, msg_atAbort);
            } else if (DeviceData_GetBreakDownload(m) == 1) {
                ret = 6;
                state = 0;
                CDispatcher_SendError2Router(m->owner, msg_atBreak);
            } else {
                switch (state) {
                case 1:
                    state = 2;
                    if (m->pbPhoneUnrestricted == 0 && sDeviceData_PhoneGetPhonebooks(m) != 1) {
                        ret = 2;
                        state = 0;
                    }
                    break;
                case 2:
                    state = 3;
                    if (m->pbPhone[type] == 0) {
                        CDispatcher_SendInfo2Router(m->owner, msg_atUnsupported);
                        ret = 2;
                        state = 0;
                    }
                    break;
                case 3:
                    if (StarRec_PAL_strcmp(m->phoneModelData, str_vendorSonyEricsson) == 0) {
                        blockSize = 5;
                        CDispatcher_SendInfo2Router(m->owner, msg_atSonyEricsson);
                    } else if (StarRec_PAL_strcmp(m->phoneModelData, str_vendorSamsung) == 0) {
                        blockSize = 3;
                        CDispatcher_SendInfo2Router(m->owner, msg_atSamsung);
                    } else
                        blockSize = m->atBlockSize;
                    ret = sDeviceData_PhoneReadPhonebookProperty(m, type, &prop, m->propRetries);
                    if (ret == 1) {
                        if (prop.first == 0 && prop.last == 0 && prop.used == 0 && prop.total == 0) {
                            ret = 11;
                            state = 0;
                        } else if (prop.first > prop.last) {
                            ret = 11;
                            state = 0;
                        } else {
                            ret = sDeviceData_AddStorageProperties(m, phone, &prop);
                            if (ret == 1) {
                                first = prop.first;
                                state = 4;
                            } else
                                state = 0;
                        }
                    } else
                        state = 0;
                    break;
                case 4:
                    if ((m->flags & 2) != 0 && m->callState == 0)
                        StarRec_PAL_msleep(200);
                    else if (prop.total > 0 && prop.used == 0) {
                        ret = 1;
                        state = 0;
                    } else if (prop.total > 0 && prop.used > 0 && total >= prop.used) {
                        ret = 1;
                        state = 0;
                    } else if (first > prop.last) {
                        ret = 1;
                        state = 0;
                    } else {
                        last = first + blockSize - 1;
                        if (last > prop.last)
                            last = prop.last;
                        ret = sDeviceData_PhoneReadPhonebookEntry(m, type, first, last, &entries, &count);
                        if (ret == 1) {
                            if (count != 0) {
                                index = 0;
                                state = 5;
                            } else
                                first += blockSize;
                        } else
                            state = 0;
                    }
                    break;
                case 5:
                    ret = 5;
                    if (entries == 0)
                        state = 0;
                    else {
                        ret = sDeviceData_InsertBasicData(m, type, &entries[index], phone);
                        switch ((unsigned int)ret) {
                        case 1:
                            index++;
                            total++;
                            if ((unsigned int)index >= count) {
                                first += blockSize;
                                StarRec_PAL_MemFree(entries);
                                entries = 0;
                                state = 4;
                            } else
                                state = 5;
                            break;
                        case 7:
                            state = 0;
                            break;
                        case 10:
                            state = 0;
                            break;
                        default:
                            state = 0;
                            break;
                        }
                    }
                    break;
                default:
                    state = 0;
                    break;
                }
            }
        } while (state != 0);
    }
    if (entries != 0)
        StarRec_PAL_MemFree(entries);
    return ret;
}

static int sDeviceData_DownloadViaEvtMode(struct DD *const m, const int type, const int phone)
{
    struct MsgQueueStatus st;
    struct DdMsg *msg;
    unsigned int timeout;
    int ret;
    int state;

    ret = 5;
    state = 1;
    memset(&st, 0, sizeof(st));
    timeout = 0;
    msg = 0;
    if (m == 0)
        ret = 4;
    else {
        CDispatcher_SendInfo2Router(m->owner, msg_evtTry);
        do {
            if (DeviceData_GetControlMode(m) != 2) {
                ret = 6;
                state = 0;
                CDispatcher_SendInfo2Router(m->owner, msg_evtAbort);
            } else if (DeviceData_GetBreakDownload(m) == 1) {
                ret = 6;
                state = 0;
                CDispatcher_SendError2Router(m->owner, msg_evtBreak);
            } else {
                switch (state) {
                case 1:
                    m->flags |= 1;
                    if (DD_PhoneDownloadDeviceData_Call(m, type) == 1) {
                        ret = 11;
                        state = 0;
                    } else
                        state = 2;
                    break;
                case 2:
                    timeout = m->evtTimeout;
                    state = 3;
                    break;
                case 3:
                    if (MsgQueue_GetStatus(m->msgQueue, &st) != 0) {
                        state = 0;
                        CDispatcher_SendError2Router(m->owner, msg_evtGetStatusFailed);
                    } else
                        state = st.count > 0 ? 5 : 4;
                    break;
                case 4:
                    StarRec_PAL_msleep(200);
                    if ((m->flags & 2) == 0 || m->callState != 0)
                        timeout--;
                    if (timeout == 0) {
                        ret = 11;
                        state = 0;
                        CDispatcher_SendError2Router(m->owner, msg_evtTimeout);
                    } else
                        state = 3;
                    break;
                case 5:
                    sDeviceData_DeleteMsgQueueData(m, &msg);
                    if (StarRec_PAL_MsgQueueReceive(m->msgQueue, &msg) != 0) {
                        ret = 5;
                        state = 0;
                        CDispatcher_SendError2Router(m->owner, msg_evtReceiveFailed);
                    } else if (msg == 0) {
                        ret = 5;
                        state = 0;
                        CDispatcher_SendError2Router(m->owner, msg_evtInvalidEntry);
                    } else {
                        switch (msg->type) {
                        case 0:
                            state = 6;
                            break;
                        case 1:
                            m->flags &= ~1;
                            ret = 1;
                            state = 0;
                            if (msg->result != 1)
                                ret = DeviceData_FromPhoneResult(msg->result);
                            break;
                        default:
                            state = 0;
                            break;
                        }
                    }
                    break;
                case 6:
                    if (msg == 0) {
                        ret = 5;
                        state = 0;
                    } else {
                        ret = sDeviceData_InsertBasicData(m, type, (struct DdPbEntry *)&msg->result, phone);
                        switch ((unsigned int)ret) {
                        case 1:
                            state = 2;
                            break;
                        case 7:
                            state = 0;
                            break;
                        case 10:
                            state = 0;
                            break;
                        default:
                            state = 0;
                            break;
                        }
                    }
                    break;
                default:
                    state = 0;
                    break;
                }
            }
        } while (state != 0);
        m->flags &= ~1;
        sDeviceData_DeleteMsgQueueData(m, &msg);
        sDeviceData_ClearMsgQueue(m);
    }
    return ret;
}

static int sDeviceData_DownloadViaEvtModeMultiple(struct DD *const m, const int type, const int phone)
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
                CDispatcher_SendError2Router(m->owner, msg_evtNotOpen);
            } else if (DeviceData_GetBreakDownload(m) == 1) {
                ret = 6;
                state = 3;
                CDispatcher_SendError2Router(m->owner, msg_evtBreak);
            } else {
                switch (state) {
                case 0:
                    ret = sDeviceData_DownloadViaEvtMode(m, type, phone);
                    if (ret == 1 || ret == 2)
                        state = 3;
                    else
                        state = 1;
                    break;
                case 1:
                    if (retries++ < m->evtRetries) {
                        char buf[256];

                        *buf = str_empty[0];
                        memset(buf + 1, 0, sizeof(buf) - 1);
                        state = 2;
                        StarRec_PAL_sprintf(buf, fmt_evtRetry, m->evtWaits * 200);
                        waits = 0;
                        CDispatcher_SendInfo2Router(m->owner, buf);
                    } else
                        state = 3;
                    break;
                case 2:
                    if (waits++ < m->evtWaits)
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

static int sDeviceData_DownloadViaIrMC(struct DD *const m, const int type, const int phone)
{
    struct MsgQueueStatus st;
    char text[64];
    int handle;
    struct DdMsg *msg;
    int inserted;
    unsigned int timeout;
    int opened;
    int connected;
    int daConnected;
    int reading;
    int ret;
    int state;

    ret = 5;
    memset(&st, 0, sizeof(st));
    timeout = 0;
    msg = 0;
    handle = -1;
    opened = 0;
    reading = 0;
    connected = 0;
    daConnected = 0;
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
                CDispatcher_SendError2Router(m->owner, msg_irmcBreak);
            }
            switch (state) {
            case 1:
                CDispatcher_SendInfo2Router(m->owner, msg_irmcTry);
                state = 2;
                break;
            case 2:
                state = 3;
                if (m->irmcUnrestricted == 0 && sDeviceData_DataAccessGetPhonebooks(m, 3) != 1) {
                    ret = 2;
                    state = 0;
                }
                break;
            case 3:
                state = 4;
                if (m->irmcStorage[type] == 0) {
                    CDispatcher_SendInfo2Router(m->owner, msg_irmcUnsupported);
                    state = 0;
                    ret = 2;
                }
                break;
            case 4:
                if (DD_BssIrmcOpen_Call(m, &handle) != 0) {
                    state = 0;
                    CDispatcher_SendError2Router(m->owner, msg_irmcOpenFailed);
                } else {
                    opened = -1;
                    state = 5;
                }
                break;
            case 5:
                if (DD_BssIrmcConnect_Call(m, handle, m->address) != 0) {
                    ret = 3;
                    state = 17;
                    CDispatcher_SendInfo2Router(m->owner, msg_irmcConnectFailed);
                } else {
                    m->flags |= 1;
                    connected = -1;
                    state = 6;
                }
                break;
            case 6:
                state = 7;
                if (DD_DASetEventDestination_Call(m) != 0) {
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_irmcSetEventDestFailed);
                }
                break;
            case 7:
                state = 8;
                if (DD_DAOpen_Call(m, str_bssIrmc, handle, str_serviceIrmc, str_formatNone) != 0) {
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_irmcDaOpenFailed);
                }
                break;
            case 8:
                state = 9;
                if (DD_DASelectModel_Call(m, m->phoneModelData) != 0) {
                    ret = 3;
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_irmcSelectModelFailed);
                }
                break;
            case 9:
                if (DD_DAConnect_Call(m) != 0) {
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_irmcDaConnectFailed);
                } else {
                    daConnected = -1;
                    state = 10;
                }
                break;
            case 10:
                if (DeviceData_DAReadPhoneBook_AsyncCall(m, type) != 0) {
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_irmcReadPhoneBookFailed);
                } else {
                    reading = -1;
                    state = 11;
                }
                break;
            case 11:
                timeout = m->irmcTimeout * 1000 / 200;
                state = 13;
                break;
            case 13:
                if (MsgQueue_GetStatus(m->msgQueue, &st) != 0) {
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_irmcGetStatusFailed);
                } else {
                    if (st.count > 0) {
                        state = 17;
                        if (sDeviceData_FlowControl(m, st.count) == 1)
                            state = 15;
                    } else
                        state = 14;
                }
                break;
            case 14:
                StarRec_PAL_msleep(200);
                if (--timeout != 0) {
                    if (timeout * 200 % 1000 == 0) {
                        StarRec_PAL_sprintf(text, fmt_irmcTimeoutIn, timeout * 200 / 1000);
                        CDispatcher_SendInfo2Router(m->owner, text);
                    }
                    state = 13;
                } else {
                    CDispatcher_SendError2Router(m->owner, msg_irmcTimeout);
                    state = 17;
                    ret = 11;
                }
                break;
            case 15:
                sDeviceData_DeleteMsgQueueData(m, &msg);
                if (StarRec_PAL_MsgQueueReceive(m->msgQueue, &msg) != 0) {
                    ret = 5;
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_irmcReceiveFailed);
                } else if (msg == 0) {
                    ret = 5;
                    state = 17;
                    CDispatcher_SendError2Router(m->owner, msg_irmcInvalidEntry);
                } else {
                    switch (msg->type) {
                    case 1:
                        m->flags &= ~1;
                        reading = 0;
                        ret = 1;
                        state = 17;
                        if (msg->result != 1)
                            ret = DeviceData_FromPhoneResult(msg->result);
                        break;
                    case 2:
                        connected = 0;
                        ret = 6;
                        state = 17;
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
                    switch ((unsigned int)DeviceData_InsertExtendedData(m, &msg->result, type, phone, &inserted)) {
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
                }
                break;
            case 17:
                if (reading != 0)
                    DD_DAPhoneBookCancel_Call(m);
                if (daConnected != 0)
                    DD_DADisconnect_Call(m);
                DD_DAClose_Call(m);
                if (connected != 0)
                    DD_BssIrmcDisconnect_Call(m, handle, m->address);
                if (opened != 0)
                    DD_BssIrmcClose_Call(m, handle);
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

static int sDeviceData_DownloadViaIRMCMultiple(struct DD *const m, const int type, const int phone)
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
                CDispatcher_SendError2Router(m->owner, msg_irmcNotOpen);
            } else if (DeviceData_GetBreakDownload(m) == 1) {
                ret = 6;
                state = 3;
                CDispatcher_SendError2Router(m->owner, msg_irmcBreakMultiple);
            } else {
                switch (state) {
                case 0:
                    ret = sDeviceData_DownloadViaIrMC(m, type, phone);
                    if (ret == 1 || ret == 2)
                        state = 3;
                    else
                        state = 1;
                    break;
                case 1:
                    state = 3;
                    if (retries++ < m->irmcRetries) {
                        state = 2;
                        waits = 0;
                        CDispatcher_SendInfo2Router(m->owner, msg_irmcRetryDownload);
                    }
                    break;
                case 2:
                    if (waits++ < m->irmcWaits)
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

int sDeviceData_ProcessDownload(struct DD *const m, const int type, int phone, int *const results)
{
    int skip;
    unsigned int idx;
    int ret;
    int loop;
    int saved;

    skip = 0;
    idx = 0;
    if (m != 0) {
        if (results == 0)
            CDispatcher_SendError2Router(m->owner, msg_invalidResults);
        else {
            if (m->callState == 1 && type == 0)
                skip = 1;
            do {
                if (DeviceData_GetControlMode(m) != 2) {
                    loop = 0;
                    CDispatcher_SendError2Router(m->owner, msg_notOpen);
                } else if (DeviceData_GetBreakDownload(m) == 1) {
                    loop = 0;
                    CDispatcher_SendError2Router(m->owner, msg_break);
                } else {
                    ret = 2;
                    switch (m->services[idx]) {
                    case 1:
                        ret = sDeviceData_DownloadViaAT(m, type, phone);
                        break;
                    case 2:
                        if (skip == 0)
                            ret = sDeviceData_DownloadViaEvtModeMultiple(m, type, phone);
                        break;
                    case 3:
                        if (skip == 0 && DeviceData_IsValidAddress(m->address) != 0)
                            ret = sDeviceData_DownloadViaIRMCMultiple(m, type, phone);
                        break;
                    case 9:
                        if (skip == 0 && DeviceData_IsValidAddress(m->address) != 0)
                            ret = sDeviceData_DownloadViaPBFTPMultiple(m, type, phone);
                        break;
                    case 4:
                    case 5:
                        if (skip == 0) {
                            if (DeviceData_IsValidAddress(m->address) != 0)
                                ret = sDeviceData_DownloadViaFBUSMultiple(m, m->services[idx], type, phone);
                            if (StarRec_PAL_strcmp(m->phoneModelData, str_vendorNokia) == 0 && m->services[idx] == 5
                                && (ret == 6 || ret == 11 || ret == 2 || ret == 3)) {
                                char buf[160];

                                StarRec_PAL_sprintf(buf, msg_noteNokia);
                                CDispatcher_SendInfo2Router(m->owner, buf);
                            }
                        }
                        break;
                    case 6:
                    case 7:
                        saved = m->pbapTimeout;
                        if (type != 1)
                            m->pbapTimeout = 90;
                        if (skip == 0 && DeviceData_IsValidAddress(m->address) != 0)
                            ret = sDeviceData_DownloadViaPBAP(m, m->services[idx], type, phone);
                        if (type != 1)
                            m->pbapTimeout = saved;
                        break;
                    case 8:
                        if (skip == 0 && DeviceData_IsValidAddress(m->address) != 0)
                            ret = sDeviceData_DownloadViaSyncMLMultiple(m, type, phone);
                        break;
                    default:
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_invalidService);
                        break;
                    }
                    results[idx] = ret;
                    idx++;
                    if (idx >= m->numServices || ret == 1 || ret == 6 || ret == 5 || ret == 4 || ret == 7 || ret == 9
                        || ret == 10 || (ret == 11 && m->background == 0))
                        loop = 0;
                    else {
                        char sql[64];
                        char **table;
                        int rows;
                        int cols;

                        memcpy(sql, str_crlf, sizeof(sql));
                        loop = 1;
                        table = 0;
                        rows = 0;
                        cols = 0;
                        StarRec_PAL_sprintf(sql, fmt_deleteObjects, phone);
                        if (ObjectAccessCore_SQLExecute(m->db, sql, &table, &rows, &cols) != 1) {
                            loop = 0;
                            CDispatcher_SendError2Router(m->owner, msg_sqlFailed);
                            results[idx] = 6;
                        }
                        ObjectAccessCore_SQLFree(m->db, table);
                    }
                }
            } while (loop == 1);
        }
    }
    return 1;
}
