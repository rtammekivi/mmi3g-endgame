/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PbData {
    char pad00[0x10];
    int synced;
    char pad14[0x24 - 0x14];
};

struct PB {
    void *owner;
    char pad004[0xa0 - 0x004];
    int downloadTimeout;
    char pad0a4[0xd0 - 0x0a4];
    unsigned int flags;
    char pad0d4[0x2f8 - 0x0d4];
    char phoneModelData[0x380 - 0x2f8];
    void *msgQueue;
    char pad384[0x3f4 - 0x384];
    struct PbData simPbData[13];
    struct PbData phonePbData[13];
};

struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct PbMsg {
    int type;
    char entry[1];
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int StarRec_PAL_MsgQueueReceive(void *q, struct PbMsg **msg) __asm__("FUN_08047adc");
int MsgQueue_GetStatus(void *queue, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Contained(void *arr, const char *str) __asm__("FUN_08046fec");
int Phonebook_GetControlMode(struct PB *m) __asm__("FUN_08053858");
int sPhonebook_ClearMsgQueue(struct PB *m) __asm__("FUN_08053018");
int sPhonebook_Insert(struct PB *pb, void *entry, struct PbData *pbData) __asm__("FUN_08054a4c");
int PB_DAOpen_Call(struct PB *m, const char *pCommInstName, long handle, const char *pService)
    __asm__("FUN_08059c74");
int PB_DAClose_Call(struct PB *m) __asm__("FUN_08059ef4");
int PB_DASetEventDestination_Call(struct PB *m) __asm__("FUN_0805a200");
int PB_DASelectModel_Call(struct PB *m, void *pPhoneModelData) __asm__("FUN_0805a60c");
int PB_DAGetPhonebookInfo_Call(struct PB *m, void *pPhoneModelData, const char *pService, void *pPhonebookList,
                               int *pDataAccessResult) __asm__("FUN_0805b62c");
int PB_DAGetSystemStatus_Call(struct PB *m, int *pStatus) __asm__("FUN_0805b97c");
int PbType_toStr(int type, const char **str) __asm__("FUN_0805c570");
int Phonebook_FromPhoneResult(int r) __asm__("FUN_0805c5e0");
int Phonebook_DASynchronize_Call(struct PB *m, int type, int *pCallId) __asm__("FUN_0805f8f4");
int Phonebook_DASynchronize_Abort(struct PB *m, int callId) __asm__("FUN_0805fa9c");

extern const char str_service[] __asm__("s_08250230");
extern const char msg_strArrayInitFailed[] __asm__("s_08250678");
extern const char msg_getPhonebookInfoFailed[] __asm__("s_082506c4");
extern const char msg_typeStringFailed[] __asm__("s_08250718");
extern const char msg_setEventDestFailed[] __asm__("s_08250768");
extern const char str_bssSyncml[] __asm__("s_082507c0");
extern const char msg_daOpenFailed[] __asm__("s_082507cc");
extern const char msg_selectModelFailed[] __asm__("s_0825081c");
extern const char msg_synchronizeFailed[] __asm__("s_0825086c");
extern const char msg_getStatusFailed[] __asm__("s_082508c4");
extern const char msg_retry[] __asm__("s_08250910");
extern const char msg_timeout[] __asm__("s_08250950");
extern const char msg_receiveFailed[] __asm__("s_08250984");
extern const char msg_invalidEntry[] __asm__("s_082509d0");

int sPhonebook_DownloadViaSyncML(struct PB *pb, int type, int phone) __asm__("FUN_080568c0");

int sPhonebook_DownloadViaSyncML(struct PB *pb, int type, int phone)
{
    struct MsgQueueStatus st;
    void *list;
    int dataAccessResult;
    const char *typeStr;
    int callId;
    int sysStatus;
    struct PbMsg *msg;
    int timeout;
    int syncing;
    int aborted;
    struct PbData *pbData;
    int opened;
    int ret;
    int state;

    memset(&st, 0, sizeof(st));
    timeout = 0;
    pbData = 0;
    msg = 0;
    opened = 0;
    syncing = 0;
    list = 0;
    dataAccessResult = 1;
    typeStr = 0;
    callId = 0;
    aborted = 0;
    ret = 5;
    state = 1;
    if (pb != 0) {
        do {
            switch (Phonebook_GetControlMode(pb)) {
            case 0:
                if (aborted == 0) {
                    aborted = -1;
                    state = 14;
                }
                break;
            case 1:
                if (aborted == 0) {
                    aborted = -1;
                    state = 14;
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
            switch (state) {
            case 1:
                if (phone == 0)
                    pbData = &pb->simPbData[type];
                else
                    pbData = &pb->phonePbData[type];
                state = 2;
                if (GCFStrArray_Init(&list) != 0) {
                    state = 0;
                    CDispatcher_SendError2Router(pb->owner, msg_strArrayInitFailed);
                }
                break;
            case 2:
                if (PB_DAGetPhonebookInfo_Call(pb, pb->phoneModelData, str_service, list, &dataAccessResult) != 0) {
                    state = 0;
                    CDispatcher_SendError2Router(pb->owner, msg_getPhonebookInfoFailed);
                } else if (dataAccessResult == 1) {
                    if (PbType_toStr(type, &typeStr) == 1) {
                        ret = 3;
                        state = 0;
                        CDispatcher_SendError2Router(pb->owner, msg_typeStringFailed);
                    } else {
                        state = 6;
                        if (GCFStrArray_Contained(list, typeStr) != 6) {
                            ret = 3;
                            state = 0;
                        }
                    }
                } else {
                    state = 0;
                    if (dataAccessResult == 2)
                        ret = 3;
                }
                break;
            case 6:
                state = 15;
                if (pbData != 0) {
                    state = 3;
                    pbData->synced = 0;
                }
                break;
            case 3:
                state = 4;
                if (PB_DASetEventDestination_Call(pb) != 0) {
                    state = 15;
                    CDispatcher_SendError2Router(pb->owner, msg_setEventDestFailed);
                }
                break;
            case 4:
                if (PB_DAOpen_Call(pb, str_bssSyncml, -1, str_service) != 0) {
                    state = 15;
                    CDispatcher_SendError2Router(pb->owner, msg_daOpenFailed);
                } else {
                    opened = -1;
                    state = 5;
                }
                break;
            case 5:
                state = 7;
                if (PB_DASelectModel_Call(pb, pb->phoneModelData) != 0) {
                    ret = 3;
                    state = 15;
                    CDispatcher_SendError2Router(pb->owner, msg_selectModelFailed);
                }
                break;
            case 7:
                pb->flags |= 1;
                if (Phonebook_DASynchronize_Call(pb, type, &callId) != 0) {
                    state = 15;
                    CDispatcher_SendError2Router(pb->owner, msg_synchronizeFailed);
                } else {
                    syncing = -1;
                    state = 8;
                }
                break;
            case 8:
                timeout = pb->downloadTimeout;
                state = 10;
                break;
            case 10:
                if (MsgQueue_GetStatus(pb->msgQueue, &st) != 0) {
                    state = 15;
                    CDispatcher_SendError2Router(pb->owner, msg_getStatusFailed);
                } else
                    state = st.count > 0 ? 12 : 11;
                break;
            case 11:
                StarRec_PAL_msleep(200);
                state = 10;
                if (--timeout == 0) {
                    sysStatus = 0;
                    if (PB_DAGetSystemStatus_Call(pb, &sysStatus) != 1 && sysStatus == 2) {
                        state = 8;
                        CDispatcher_SendInfo2Router(pb->owner, msg_retry);
                    } else {
                        state = 15;
                        CDispatcher_SendError2Router(pb->owner, msg_timeout);
                        ret = 6;
                    }
                }
                break;
            case 12:
                if (msg != 0) {
                    StarRec_PAL_MemFree(msg);
                    msg = 0;
                }
                if (StarRec_PAL_MsgQueueReceive(pb->msgQueue, &msg) != 0) {
                    state = 15;
                    CDispatcher_SendError2Router(pb->owner, msg_receiveFailed);
                } else if (msg == 0) {
                    state = 15;
                    CDispatcher_SendError2Router(pb->owner, msg_invalidEntry);
                } else if (msg->type == 0)
                    state = 13;
                else {
                    state = 15;
                    if (msg->type == 1) {
                        pb->flags &= ~1;
                        syncing = 0;
                        ret = 1;
                        if (*(int *)msg->entry != 1)
                            ret = Phonebook_FromPhoneResult(*(int *)msg->entry);
                    }
                }
                break;
            case 13:
                if (msg == 0) {
                    state = 15;
                    CDispatcher_SendError2Router(pb->owner, msg_invalidEntry);
                } else {
                    switch (sPhonebook_Insert(pb, msg->entry, pbData)) {
                    case 1:
                        state = 8;
                        break;
                    case 7:
                        state = 15;
                        ret = 1;
                        break;
                    default:
                        state = 15;
                        break;
                    }
                }
                break;
            case 14:
                state = 15;
                if (syncing == -1) {
                    Phonebook_DASynchronize_Abort(pb, callId);
                    syncing = 0;
                    state = 8;
                }
                break;
            case 15:
                if (opened == -1)
                    PB_DAClose_Call(pb);
                state = 0;
                break;
            case 9:
            default:
                state = 0;
                break;
            }
        } while (state != 0);
        pb->flags &= ~1;
        if (msg != 0)
            StarRec_PAL_MemFree(msg);
        if (list != 0)
            GCFStrArray_DeInit(&list);
        sPhonebook_ClearMsgQueue(pb);
    }
    return ret;
}
