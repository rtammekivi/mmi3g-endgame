/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char msg_invalid_param[] __asm__("s_082568dc");
extern const char key_vendor[] __asm__("s_082545c0");
extern const char msg_vendor_failed[] __asm__("s_08256930");
extern const char key_model[] __asm__("s_08254334");
extern const char msg_model_failed[] __asm__("s_08256988");
extern const char key_version[] __asm__("s_0825433c");
extern const char msg_version_failed[] __asm__("s_082569e0");
extern const char key_service[] __asm__("s_08253bd4");
extern const char msg_service_failed[] __asm__("s_08256a38");

struct PBPhonebookInfo {
    char vendor[32];
    char model[32];
    int version;
};

struct PBReq {
    void *owner;
    struct PBPhonebookInfo *info;
    const char *service;
};

int sPB_DAGetPhonebookInfo_CallDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0805b7d8");

int sPB_DAGetPhonebookInfo_CallDataComposeFunc(void *pCallGCFStruct, void *pData)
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
    } else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_version, pReq->info->version) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_version_failed);
    } else if (({ int r_ = GCFStruct_AppendIdentFV(pCallGCFStruct, key_service, pReq->service); asm volatile ("" : : "r" (busy)); r_; }) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_service_failed);
    }
    return ret;
}
