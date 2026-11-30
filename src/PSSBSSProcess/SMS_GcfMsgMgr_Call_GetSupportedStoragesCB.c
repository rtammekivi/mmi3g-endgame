/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
};

struct SMS_callCtx {
    struct SMS *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int SMS_PhoneSMSReadStorages_Call(struct SMS *m, int **ppReadStorageList, unsigned int *pNumReadStorages,
                                  int **ppWriteStorageList, unsigned int *pNumWriteStorages, int **ppReceiveStorageList,
                                  unsigned int *pNumReceiveStorages, int *pPhoneResult) __asm__("FUN_08094fbc");
int SMS_FromPhoneResult(int r) __asm__("FUN_08097b60");
int sSMS_StorageFromPhone(unsigned int storage) __asm__("FUN_08090f46");
int sSMS_GetDeviceID(struct SMS *sms, unsigned int storage, int create, int *id) __asm__("FUN_08091120");
int SMS_GetSupportedStorages_SysCallResp(struct SMS *m, void *pCallGCFStruct, int result,
                                         int *pStorageTypes, int *const pDeviceIds) __asm__("FUN_08098a6c");

extern const char msg_notOpen[] __asm__("s_082a723c");
extern const char msg_respFailed[] __asm__("s_082a7280");
extern const char msg_aborted[] __asm__("s_082a72ec");
extern const char msg_discarded[] __asm__("s_082a734c");

void SMS_GcfMsgMgr_Call_GetSupportedStoragesCB(void *arg, int status) __asm__("FUN_080919cc");

void SMS_GcfMsgMgr_Call_GetSupportedStoragesCB(void *arg, int status)
{
    struct SMS_callCtx *ctx = arg;
    int types[4];
    int ids[4];
    unsigned int nWr;
    int *rxList;
    unsigned int nRx;
    int phoneResult;
    int *rdList;
    unsigned int nRd;
    int *wrList;
    int result;
    unsigned int i;
    unsigned int j;
    int s;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            StarRec_PAL_memset(types, 0, sizeof(types));
            StarRec_PAL_memset(ids, 0, sizeof(ids));
            if (SMS_GetControlMode(ctx->m) != 2) {
                result = 3;
                CDispatcher_SendError2Router(ctx->m->owner, msg_notOpen);
            } else {
                int r = SMS_PhoneSMSReadStorages_Call(ctx->m, &rdList, &nRd, &wrList, &nWr, &rxList, &nRx,
                                                      &phoneResult);
                result = 5;
                if (r == 0) {
                    result = SMS_FromPhoneResult(phoneResult);
                    if (result == 1) {
                        for (i = 0; i < 4; i++) {
                            s = sSMS_StorageFromPhone(i);
                            if (i == 3)
                                types[3] = 1;
                            if (types[i] == 0) {
                                for (j = 0; j < nRd; j++) {
                                    if (rdList[j] == s) {
                                        types[i] = 1;
                                        break;
                                    }
                                }
                            }
                            if (types[i] == 0) {
                                for (j = 0; j < nWr; j++) {
                                    if (wrList[j] == s) {
                                        types[i] = 1;
                                        break;
                                    }
                                }
                            }
                            if (types[i] == 0) {
                                for (j = 0; j < nRx; j++) {
                                    if (rxList[j] == s) {
                                        types[i] = 1;
                                        break;
                                    }
                                }
                            }
                            if (types[i] == 1) {
                                if (sSMS_GetDeviceID(ctx->m, i, 1, &ids[i]) != 1)
                                    ids[i] = 0;
                            }
                        }
                        StarRec_PAL_MemFree(rdList);
                        StarRec_PAL_MemFree(wrList);
                        StarRec_PAL_MemFree(rxList);
                    }
                }
            }
            if (SMS_GetSupportedStorages_SysCallResp(ctx->m, ctx->req, result, types, ids) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (SMS_GetSupportedStorages_SysCallResp(ctx->m, ctx->req, 6, 0, 0) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
