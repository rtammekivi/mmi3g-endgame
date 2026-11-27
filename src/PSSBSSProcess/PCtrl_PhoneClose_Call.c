/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct CDispatcher;

struct PCtrl_svc {
    int f0;
    void *router;
};

struct PCtrl {
    void *owner;
    struct PCtrl_svc *svc;
    char pad8[0x1c - 8];
    void *sysCallMgr;
};

struct PCtrl_inst {
    int f0;
    char name[0x40];
};

struct PhoneClose_resp {
    struct CDispatcher *owner;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_GetPhoneResultID(const char *s, int *out) __asm__("FUN_08149588");
int sPCtrl_PhoneClose_respDataDecompFunc(void *gcf, struct PhoneClose_resp *resp) __asm__("FUN_08144a5c");
int PCtrl_PhoneClose_Call(struct PCtrl *p, struct PCtrl_inst *pInstData) __asm__("FUN_08144900");

extern const char str_empty[] __asm__("d_0833b0af+1");
extern const char msg_pcInst[] __asm__("s_0833b854");
extern const char str_close[] __asm__("s_0833b88c");
extern const char msg_pcTooLong[] __asm__("s_0833b894");
extern const char msg_pcInitFailed[] __asm__("s_0833b8c8");
extern const char msg_pcCallFailed[] __asm__("s_0833b918");
extern const char msg_pcTimeout[] __asm__("s_0833b954");
extern const char msg_pcSendFailed[] __asm__("s_0833b990");
extern const char msg_pcDecompBadGcf[] __asm__("s_0833b9d4");
extern const char id_result[] __asm__("s_0833b794");
extern const char msg_pcResultFailed[] __asm__("s_0833ba20");
extern const char msg_pcResultIdFailed[] __asm__("s_0833ba80");

int PCtrl_PhoneClose_Call(struct PCtrl *p, struct PCtrl_inst *pInstData)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    char name[64];
    struct PhoneClose_resp resp;

    name[0] = str_empty[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (p != 0) {
        if (pInstData == 0)
            CDispatcher_SendError2Router(p->owner, msg_pcInst);
        else {
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            resp.owner = p->owner;
            resp.result = 0;
            if (StarRec_PAL_strlen(pInstData->name) + StarRec_PAL_strlen(str_close) > 63)
                CDispatcher_SendError2Router(p->owner, msg_pcTooLong);
            else {
                StarRec_PAL_strcpy(name, pInstData->name);
                StarRec_PAL_strcat(name, str_close);
                if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, name, 0,
                                                   0, &resp,
                                                   sPCtrl_PhoneClose_respDataDecompFunc) != 0)
                    CDispatcher_SendError2Router(p->owner, msg_pcInitFailed);
                else {
                    switch (SysCallMgr_Send(p->sysCallMgr, &sc, 10)) {
                    case 0:
                        if (resp.result != 1)
                            CDispatcher_SendError2Router(p->owner, msg_pcCallFailed);
                        else
                            ret = 0;
                        break;
                    case 4:
                        CDispatcher_SendError2Router(p->owner, msg_pcTimeout);
                        break;
                    default:
                        CDispatcher_SendError2Router(p->owner, msg_pcSendFailed);
                    }
                }
            }
        }
    }
    return ret;
}

int sPCtrl_PhoneClose_respDataDecompFunc(void *gcf, struct PhoneClose_resp *resp)
{
    int busy;
    const char *ident;
    int ret = 0;

    ident = 0;
    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_pcDecompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_pcResultFailed);
    } else if (PCtrl_GetPhoneResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_pcResultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
