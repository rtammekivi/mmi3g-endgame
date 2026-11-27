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
int GCFStruct_GetInteger(void *gcf, const char *key, long **value) __asm__("FUN_08048fc0");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
char *sPhone_CreateCallName(const char *a, const char *b) __asm__("FUN_081303b8");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int ResponseMgr_Add(void *mgr, void *resp, int **id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_StartUpdateCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08136288");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_suInvalid[] __asm__("s_0832cc10");
extern const char msg_suType[] __asm__("s_0832cc40");
extern const char msg_suRespHeader[] __asm__("s_0832cc74");
extern const char id_dataSize[] __asm__("s_0832ccb8");
extern const char msg_suDataSize[] __asm__("s_0832ccc4");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_suNotOpen[] __asm__("s_0832cd08");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_suPaused[] __asm__("s_0832cd38");
extern const char msg_suPhoneType[] __asm__("s_0832cd68");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_suInit[] __asm__("s_0832cd98");
extern const char call_startUpdate[] __asm__("s_0832cdd0");
extern const char msg_suCallName[] __asm__("s_0832cde0");
extern const char msg_suAddAddr[] __asm__("s_0832ce20");
extern const char msg_suCallId[] __asm__("s_0832ce60");
extern const char id_datasize[] __asm__("s_0832cea4");
extern const char msg_suIdent[] __asm__("s_0832ceb0");
extern const char msg_suRespAdd[] __asm__("s_0832cef8");
extern const char msg_suSend[] __asm__("s_0832cf30");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_suResp[] __asm__("s_0832cf7c");

int sPhone_StartUpdateCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    char *name = 0;
    const char *result = res_ok;
    void *resp;
    long *dataSize;
    struct GCFStruct *gcf;
    int *callId;
    struct sPhone *p;

    dataSize = 0;
    gcf = 0;
    resp = 0;
    callId = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_suInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_suType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_suRespHeader);
                err = 1;
            } else if (GCFStruct_GetInteger(msg, id_dataSize, &dataSize) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_suDataSize);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_suNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_suPaused);
                result = res_notAllowed;
            } else if (p->phoneType != 1) {
                CDispatcher_SendError2Router(p->owner, msg_suPhoneType);
                result = res_notAllowed;
            } else if (GCFStruct_Init(&gcf) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_suInit);
                err = 1;
            } else if ((name = sPhone_CreateCallName(p->callPrefix, call_startUpdate)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_suCallName);
                err = 1;
            } else if (GCFStruct_AddGCFAddr(&gcf->dst, name) != 0
                       || GCFStruct_AddGCFAddr(&gcf->src, p->dstAddr) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_suAddAddr);
                err = 1;
            } else if (SysCallMgr_GetNextCallId(p->callMgr, &gcf->seq) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_suCallId);
                err = 1;
            } else {
                gcf->type = 1;
                if (GCFStruct_AppendIntFV(gcf, id_datasize, *dataSize) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_suIdent);
                    err = 1;
                } else if (ResponseMgr_Add(p->syscallRespMgr, resp, &callId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_suRespAdd);
                    err = 1;
                } else {
                    *callId = gcf->seq;
                    if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_suSend);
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
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_suResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
