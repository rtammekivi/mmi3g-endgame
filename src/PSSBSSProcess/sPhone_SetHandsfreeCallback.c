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
    char pade4[0xc68 - 0xe4];
    void *pendingResp;
    char padc6c[0xc70 - 0xc6c];
    void *callMgr;
    char padc74[0xc88 - 0xc74];
    int phoneType;
    char padc8c[0xee4 - 0xc8c];
    const char *handsfree;
    char padee8[0xeec - 0xee8];
    const char *dstAddr;
    char padef0[0xf8c - 0xef0];
    unsigned int pad0 : 4;
    unsigned int nActive : 3;
    unsigned int pad7 : 1;
    unsigned int nHeld : 3;
    unsigned int pad11 : 2;
    unsigned int nWaiting : 1;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_SetHandsfreeCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08130eec");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_hfInvalid[] __asm__("s_08327c94");
extern const char msg_hfType[] __asm__("s_08327cc4");
extern const char msg_hfRespHeader[] __asm__("s_08327cfc");
extern const char msg_hfRunning[] __asm__("s_08327d40");
extern const char id_mode[] __asm__("s_0831c054");
extern const char msg_hfMode[] __asm__("s_08327d78");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_hfNotOpen[] __asm__("s_08327dc0");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char hf_on[] __asm__("s_08321798");
extern const char hf_off[] __asm__("s_0831799c");
extern const char msg_hfNoCall[] __asm__("s_08327df4");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_hfInit[] __asm__("s_08327e24");
extern const char call_setHandsfree[] __asm__("s_08327e5c");
extern const char msg_hfAddAddr[] __asm__("s_08327e74");
extern const char msg_hfCallId[] __asm__("s_08327eb4");
extern const char msg_hfIdent[] __asm__("s_08327ef8");
extern const char msg_hfSend[] __asm__("s_08322080");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_hfResp[] __asm__("s_08327f40");

int sPhone_SetHandsfreeCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    const char *result = res_ok;
    void *resp;
    const char *mode;
    struct GCFStruct *gcf;
    struct sPhone *p;
    int found;

    mode = 0;
    gcf = 0;
    resp = 0;
    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_hfInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_hfType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_hfRespHeader);
                err = 1;
            } else if (p->pendingResp != 0) {
                CDispatcher_SendError2Router(p->owner, msg_hfRunning);
                result = res_notAllowed;
            } else if (GCFStruct_GetIdentifier(msg, id_mode, &mode) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_hfMode);
                result = res_paramError;
            } else {
                found = 0;
                if (p->notOpen != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_hfNotOpen);
                    result = res_notOpen;
                } else {
                    if (p->phoneType != 0)
                        found = 1;
                    else if (StarRec_PAL_strcmp(mode, hf_on) == 0) {
                        if (p->nActive + p->nHeld + p->nWaiting > 0
                            && StarRec_PAL_strcmp(p->handsfree, hf_off) == 0)
                            found = 1;
                    } else if (StarRec_PAL_strcmp(p->handsfree, hf_on) == 0)
                        found = 1;
                    if (found == 0) {
                        CDispatcher_SendError2Router(p->owner, msg_hfNoCall);
                        result = res_notAllowed;
                    } else if (GCFStruct_Init(&gcf) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_hfInit);
                        err = 1;
                    } else if (GCFStruct_AddGCFAddr(&gcf->dst, call_setHandsfree) != 0
                               || GCFStruct_AddGCFAddr(&gcf->src, p->dstAddr) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_hfAddAddr);
                        err = 1;
                    } else if (SysCallMgr_GetNextCallId(p->callMgr, &gcf->seq) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_hfCallId);
                        err = 1;
                    } else {
                        gcf->type = 1;
                        if (GCFStruct_AppendIdentFV(gcf, id_mode, mode) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_hfIdent);
                            err = 1;
                        } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_hfSend);
                            err = 1;
                        } else
                            p->pendingResp = resp;
                    }
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
                if (gcf != 0)
                    GCFStruct_FreeGCFStruct(gcf);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_hfResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
