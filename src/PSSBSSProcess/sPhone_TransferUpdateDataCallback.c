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
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
char *sPhone_CreateCallName(const char *a, const char *b) __asm__("FUN_081303b8");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int ResponseMgr_Add(void *mgr, void *resp, int **id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_TransferUpdateDataCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08136d94");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_tuInvalid[] __asm__("s_0832da18");
extern const char msg_tuType[] __asm__("s_0832da50");
extern const char msg_tuRespHeader[] __asm__("s_0832da8c");
extern const char id_data[] __asm__("s_08319654");
extern const char msg_tuData[] __asm__("s_0832dad8");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_tuNotOpen[] __asm__("s_0832db20");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_tuPhoneType[] __asm__("s_0832db58");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_tuInit[] __asm__("s_0832db90");
extern const char call_transferData[] __asm__("s_0832dbd0");
extern const char msg_tuCallName[] __asm__("s_0832dbe0");
extern const char msg_tuAddAddr[] __asm__("s_0832dc28");
extern const char msg_tuCallId[] __asm__("s_0832dc6c");
extern const char msg_tuIdent[] __asm__("s_0832dcb4");
extern const char msg_tuRespAdd[] __asm__("s_0832dd00");
extern const char msg_tuSend[] __asm__("s_0832dd40");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_tuResp[] __asm__("s_0832dd90");

int sPhone_TransferUpdateDataCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    char *name = 0;
    const char *result = res_ok;
    void *resp;
    char *data;
    struct GCFStruct *gcf;
    int *callId;
    struct sPhone *p;

    gcf = 0;
    resp = 0;
    callId = 0;
    data = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_tuInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_tuType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_tuRespHeader);
                err = 1;
            } else if (GCFStruct_GetString(msg, id_data, &data) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_tuData);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_tuNotOpen);
                result = res_notOpen;
            } else if (p->phoneType != 1) {
                CDispatcher_SendError2Router(p->owner, msg_tuPhoneType);
                result = res_notAllowed;
            } else if (GCFStruct_Init(&gcf) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_tuInit);
                err = 1;
            } else if ((name = sPhone_CreateCallName(p->callPrefix, call_transferData)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_tuCallName);
                err = 1;
            } else if (GCFStruct_AddGCFAddr(&gcf->dst, name) != 0
                       || GCFStruct_AddGCFAddr(&gcf->src, p->dstAddr) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_tuAddAddr);
                err = 1;
            } else if (SysCallMgr_GetNextCallId(p->callMgr, &gcf->seq) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_tuCallId);
                err = 1;
            } else {
                gcf->type = 1;
                if (GCFStruct_AppendStringFV(gcf, id_data, data) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_tuIdent);
                    err = 1;
                } else if (ResponseMgr_Add(p->syscallRespMgr, resp, &callId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_tuRespAdd);
                    err = 1;
                } else {
                    *callId = gcf->seq;
                    if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_tuSend);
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
                    CDispatcher_SendError2Router(p->owner, msg_tuResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
