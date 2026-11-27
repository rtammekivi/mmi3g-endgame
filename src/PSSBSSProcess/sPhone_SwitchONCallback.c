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
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xe0 - 0x10];
    int notOpen;
    char pade4[0xc54 - 0xe4];
    void *respMgr;
    char padc58[0xc6c - 0xc58];
    void *powerResp;
    void *callMgr;
    char padc74[0xc88 - 0xc74];
    int phoneType;
    int phoneSubType;
    char padc90[0xeec - 0xc90];
    const char *dstAddr;
    char padef0[0xf44 - 0xef0];
    const char *callPrefix;
    char padf48[0xff4 - 0xf48];
    int powerState;
    char padff8[0x1014 - 0xff8];
    void *savedResp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
char *sPhone_CreateCallName(const char *a, const char *b) __asm__("FUN_081303b8");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_SwitchONCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08130720");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_onInvalid[] __asm__("s_083274bc");
extern const char msg_onType[] __asm__("s_083274e8");
extern const char msg_onRespHeader[] __asm__("s_0832751c");
extern const char msg_onNotOpen[] __asm__("s_0832755c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_onInit[] __asm__("s_08327288");
extern const char call_setPhonePower[] __asm__("s_083272bc");
extern const char msg_onCallName[] __asm__("s_083272cc");
extern const char msg_onAddAddr[] __asm__("s_08327308");
extern const char msg_onCallId[] __asm__("s_08327344");
extern const char id_powerState[] __asm__("s_0831cc68");
extern const char power_on[] __asm__("d_08317e88+8");
extern const char msg_onIdent[] __asm__("s_08327384");
extern const char msg_onSend[] __asm__("s_083273c8");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_onResp[] __asm__("s_0832758c");

int sPhone_SwitchONCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    char *name = 0;
    const char *result = res_ok;
    void *resp;
    struct GCFStruct *gcf;
    struct sPhone *p;

    gcf = 0;
    resp = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_onInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_onType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_onRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_onNotOpen);
                result = res_notOpen;
            } else if (p->phoneType == 1 && p->callPrefix != 0) {
                if (GCFStruct_Init(&gcf) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_onInit);
                    err = 1;
                } else if ((name = sPhone_CreateCallName(p->callPrefix, call_setPhonePower)) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_onCallName);
                    err = 1;
                } else if (GCFStruct_AddGCFAddr(&gcf->dst, name) != 0
                           || GCFStruct_AddGCFAddr(&gcf->src, p->dstAddr) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_onAddAddr);
                    err = 1;
                } else if (SysCallMgr_GetNextCallId(p->callMgr, &gcf->seq) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_onCallId);
                    err = 1;
                } else {
                    gcf->type = 1;
                    if (GCFStruct_AppendIdentFV(gcf, id_powerState, power_on) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_onIdent);
                        err = 1;
                    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_onSend);
                        err = 1;
                    } else {
                        p->powerResp = resp;
                        internStarRec_PAL_free(name);
                        name = 0;
                    }
                }
            } else
                result = res_notAllowed;
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
                if (gcf != 0)
                    GCFStruct_FreeGCFStruct(gcf);
                if (name != 0)
                    internStarRec_PAL_free(name);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_onResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
