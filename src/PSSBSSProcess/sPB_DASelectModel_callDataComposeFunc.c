/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");

extern const char msg_invalid_param[] __asm__("s_08254570");
extern const char key_vendor[] __asm__("s_082545c0");
extern const char msg_vendor_failed[] __asm__("s_082545c8");
extern const char key_model[] __asm__("s_08254334");
extern const char msg_model_failed[] __asm__("s_0825461c");
extern const char key_version[] __asm__("s_0825433c");
extern const char msg_version_failed[] __asm__("s_0825466c");

struct PBPhonebookInfo {
    char vendor[32];
    char model[32];
    int version;
};

struct PBReq {
    void *owner;
    struct PBPhonebookInfo *info;
};

int sPB_DASelectModel_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0805a77c");

int sPB_DASelectModel_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct PBReq *pReq = pData;
    int ret = 0;
    register int busy asm ("r12");

    asm ("" : "=r" (busy));
    if (pReq == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_invalid_param);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_vendor, pReq->info->vendor) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_vendor_failed);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_model, pReq->info->model) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_model_failed);
    } else if (({ int r_ = GCFStruct_AppendIntFV(pCallGCFStruct, key_version, pReq->info->version); asm volatile ("" : : "r" (busy)); r_; }) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_version_failed);
    }
    return ret;
}
