/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct sPhone {
    void *owner;
    char pad04[0xe0 - 0x04];
    int notOpen;
    char pade4[0xc54 - 0xe4];
    void *respMgr;
    void *syscallRespMgr;
    char padc5c[0xc70 - 0xc5c];
    void *callMgr;
    char padc74[0xc88 - 0xc74];
    int phoneType;
    char padc8c[0xeec - 0xc8c];
    const char *dstAddr;
    char padef0[0xf44 - 0xef0];
    const char *callPrefix;
    char padf48[0x1018 - 0xf48];
    int paused;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
char *sPhone_CreateCallName(const char *a, const char *b) __asm__("FUN_081303b8");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int ResponseMgr_Add(void *mgr, void *resp, int **id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sPhone_SendFinishUpdateResp(void *p, void *gcf, const char *success, const char *result) __asm__("FUN_081214e4");
int sPhone_FinishUpdateCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813651c");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_fuInvalid[] __asm__("s_0832cfb8");
extern const char msg_fuType[] __asm__("s_0832cfe8");
extern const char msg_fuRespHeader[] __asm__("s_0832d020");
extern const char msg_fuNotOpen[] __asm__("s_0832d064");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_fuPaused[] __asm__("s_0832d098");
extern const char msg_fuPhoneType[] __asm__("s_0832d0c8");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_fuInit[] __asm__("s_0832d0fc");
extern const char call_finishUpdate[] __asm__("s_0832d134");
extern const char msg_fuCallName[] __asm__("s_0832d144");
extern const char msg_fuAddAddr[] __asm__("s_0832d184");
extern const char msg_fuCallId[] __asm__("s_0832d1c4");
extern const char msg_fuRespAdd[] __asm__("s_0832d208");
extern const char msg_fuSend[] __asm__("s_0832d244");
extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char msg_fuResp[] __asm__("s_0832d290");

int sPhone_FinishUpdateCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    char *name = 0;
    const char *result = res_ok;
    void *resp;
    struct GCFStruct *gcf;
    int *callId;
    struct sPhone *p;

    gcf = 0;
    resp = 0;
    callId = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_fuInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_fuType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_fuRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_fuNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_fuPaused);
                result = res_notAllowed;
            } else if (p->phoneType != 1) {
                CDispatcher_SendError2Router(p->owner, msg_fuPhoneType);
                result = res_notAllowed;
            } else if (GCFStruct_Init(&gcf) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_fuInit);
                err = 1;
            } else if ((name = sPhone_CreateCallName(p->callPrefix, call_finishUpdate)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_fuCallName);
                err = 1;
            } else if (GCFStruct_AddGCFAddr(&gcf->dst, name) != 0
                       || GCFStruct_AddGCFAddr(&gcf->src, p->dstAddr) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_fuAddAddr);
                err = 1;
            } else if (SysCallMgr_GetNextCallId(p->callMgr, &gcf->seq) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_fuCallId);
                err = 1;
            } else {
                gcf->type = 1;
                if (ResponseMgr_Add(p->syscallRespMgr, resp, &callId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_fuRespAdd);
                    err = 1;
                } else {
                    *callId = gcf->seq;
                    if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_fuSend);
                        ResponseMgr_Remove(p->respMgr, resp);
                        err = 1;
                    } else {
                        internStarRec_PAL_free(name);
                        name = 0;
                    }
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
                if (gcf != 0)
                    GCFStruct_FreeGCFStruct(gcf);
                if (name != 0)
                    internStarRec_PAL_free(name);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendFinishUpdateResp(p, resp, d_0830d8e2 + 2, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_fuResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
