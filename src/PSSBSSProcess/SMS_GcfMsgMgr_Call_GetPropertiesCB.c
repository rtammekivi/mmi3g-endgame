/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad004[0x10c - 0x004];
    int avail;
    char pad110[0x16c - 0x110];
    void *oacore;
};

struct SMS_property {
    int storage;
    int usedSize;
    int totalSize;
    int accessType;
};

struct SMS_getPropertiesCall {
    struct SMS *m;
    void *req;
    long *list;
    unsigned int count;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int SMS_PhoneSMSReadStorages_Call(struct SMS *m, int **ppReadStorageList, unsigned int *pNumReadStorages,
                                  int **ppWriteStorageList, unsigned int *pNumWriteStorages, int **ppReceiveStorageList,
                                  unsigned int *pNumReceiveStorages, int *pPhoneResult) __asm__("FUN_08094fbc");
int SMS_FromPhoneResult(int r) __asm__("FUN_08097b60");
int sSMS_StorageFromPhone(unsigned int storage) __asm__("FUN_08090f46");
int SMS_PhoneSMSReadProperty_Call(struct SMS *m, int storage, int *pUsed, int *pTotal, int *pPhoneResult)
    __asm__("FUN_080953d0");
int sSMS_PropertyFromPhone(unsigned int prop) __asm__("FUN_08090f6c");
int sSMS_GetDeviceID(struct SMS *sms, unsigned int storage, int create, int *id) __asm__("FUN_08091120");
int ObjectAccessCore_Object_GetIDs(void *db, int id, int id2, int **ids, int *count) __asm__("FUN_08075b54");
int SMS_GetProperties_SysCallResp(struct SMS *m, void *pCallGCFStruct, int result,
                                  struct SMS_property *smsProperties, const unsigned int count)
    __asm__("FUN_08098c40");

extern const char msg_notAvailable[] __asm__("s_082a7e70");
extern const char msg_notOpen[] __asm__("s_082a7eac");
extern const char msg_readStorages[] __asm__("s_082a7ee8");
extern const char msg_calloc[] __asm__("s_082a7f38");
extern const char msg_readTEStorages[] __asm__("s_082a7f8c");
extern const char msg_readProperty[] __asm__("s_082a7fe0");
extern const char msg_openDevice[] __asm__("s_082a803c");
extern const char msg_respFailed[] __asm__("s_082a806c");
extern const char msg_abortRespFailed[] __asm__("s_082a80bc");
extern const char msg_aborted[] __asm__("s_082a8120");
extern const char msg_discarded[] __asm__("s_082a8178");

static int sSMS_ReadTEStorages(struct SMS *m, int *pUsed, int *pTotal)
{
    int ret = 1;
    int *ids = 0;
    int count = 0;
    int devId = 0;

    if (sSMS_GetDeviceID(m, 3, 1, &devId) != 1) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_openDevice);
    } else if (ObjectAccessCore_Object_GetIDs(m->oacore, devId, 3, &ids, &count) != 1) {
        *pTotal = -1;
        *pUsed = -1;
    } else {
        *pTotal = count;
        *pUsed = count;
    }
    return ret;
}

void SMS_GcfMsgMgr_Call_GetPropertiesCB(void *arg, int status) __asm__("FUN_08092614");

void SMS_GcfMsgMgr_Call_GetPropertiesCB(void *arg, int status)
{
    struct SMS_getPropertiesCall *ctx = arg;
    struct SMS_property *props = 0;
    struct SMS_property *p;
    struct SMS *m;
    int ret = 1;
    int *readList;
    unsigned int numRead;
    int *writeList;
    unsigned int numWrite;
    int *receiveList;
    unsigned int numReceive;
    int phoneResult;
    int used;
    int total;
    unsigned int i;
    unsigned int j;
    long *l;
    long *l2;
    int r;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        m = ctx->m;
        if (status == 1) {
            readList = 0;
            writeList = 0;
            receiveList = 0;
            if (m->avail == 0) {
                ret = 3;
                CDispatcher_SendInfo2Router(m->owner, msg_notAvailable);
            } else if (SMS_GetControlMode(m) != 2) {
                ret = 3;
                CDispatcher_SendError2Router(ctx->m->owner, msg_notOpen);
            } else if (SMS_PhoneSMSReadStorages_Call(ctx->m, &readList, &numRead, &writeList, &numWrite, &receiveList,
                                                     &numReceive, &phoneResult) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(ctx->m->owner, msg_readStorages);
            } else if (phoneResult != 1)
                ret = SMS_FromPhoneResult(phoneResult);
            else if ((props = StarRec_PAL_calloc(ctx->count, sizeof(*props))) == 0) {
                ret = 5;
                CDispatcher_SendError2Router(ctx->m->owner, msg_calloc);
            } else {
                for (i = 0, p = props; i < ctx->count; i++, p++) {
                    if (ctx->list[i] != 3) {
                        if (SMS_PhoneSMSReadProperty_Call(ctx->m, sSMS_StorageFromPhone(ctx->list[i]), &used, &total,
                                                          &phoneResult) != 0) {
                            ret = 5;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_readProperty);
                        } else if (phoneResult != 1) {
                            if (ctx->count == 1)
                                ret = SMS_FromPhoneResult(phoneResult);
                            else {
                                p->storage = ctx->list[i];
                                p->totalSize = -1;
                                p->usedSize = -1;
                                p->accessType = 0;
                            }
                        } else {
                            p->accessType = 0;
                            for (j = 0; j < numRead; j++) {
                                l = ctx->list;
                                r = sSMS_PropertyFromPhone(readList[j]);
                                if (l[i] == r) {
                                    p->accessType = 1;
                                    break;
                                }
                            }
                            for (j = 0; j < numWrite; j++) {
                                l2 = ctx->list;
                                r = sSMS_PropertyFromPhone(writeList[j]);
                                if (l2[i] == r) {
                                    if (p->accessType == 1)
                                        p->accessType = 3;
                                    else
                                        p->accessType = 2;
                                    break;
                                }
                            }
                            p->storage = ctx->list[i];
                            p->totalSize = total;
                            p->usedSize = used;
                        }
                    } else {
                        ret = sSMS_ReadTEStorages(ctx->m, &p->usedSize, &p->totalSize);
                        if (ret != 1) {
                            CDispatcher_SendError2Router(ctx->m->owner, msg_readTEStorages);
                            break;
                        }
                        p->accessType = ret;
                        p->storage = 3;
                    }
                }
            }
            if (readList != 0)
                StarRec_PAL_MemFree(readList);
            if (writeList != 0)
                StarRec_PAL_MemFree(writeList);
            if (receiveList != 0)
                StarRec_PAL_MemFree(receiveList);
            if (SMS_GetProperties_SysCallResp(ctx->m, ctx->req, ret, props, ctx->count) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (SMS_GetProperties_SysCallResp(ctx->m, ctx->req, 6, 0, 0) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_abortRespFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    if (props != 0)
        StarRec_PAL_MemFree(props);
    if (ctx->list != 0)
        StarRec_PAL_MemFree(ctx->list);
    StarRec_PAL_MemFree(ctx);
}
