/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");

extern const char msg_invalid_param[] __asm__("s_08293628");
extern const char key_vendor[] __asm__("s_08293678");
extern const char msg_vendor_failed[] __asm__("s_08293680");
extern const char key_model[] __asm__("s_082933ec");
extern const char msg_model_failed[] __asm__("s_082936d4");
extern const char key_version[] __asm__("s_082933f4");
extern const char msg_version_failed[] __asm__("s_08293724");

struct DDPhonebookInfo {
    char vendor[32];
    char model[32];
    int version;
};

struct DDReq {
    void *owner;
    struct DDPhonebookInfo *info;
};

int sDD_DASelectModel_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_08085ed0");

int sDD_DASelectModel_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct DDReq *pReq = pData;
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
