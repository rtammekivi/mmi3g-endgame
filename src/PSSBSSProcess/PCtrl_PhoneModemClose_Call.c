/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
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
    char name[1];
};

struct PhoneModemClose_resp {
    void *owner;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int PCtrl_GetPhoneResultID(const char *name, int *out) __asm__("FUN_08149588");
int sPCtrl_PhoneModemClose_respDataDecompFunc(void *gcf, struct PhoneModemClose_resp *resp)
    __asm__("FUN_08147c74");
int PCtrl_PhoneModemClose_Call(struct PCtrl *m, struct PCtrl_inst *pInstData) __asm__("FUN_08147b1c");

extern const char empty[] __asm__("d_0833a859+0x857");
extern const char msg_badInstData[] __asm__("s_0833f6b4");
extern const char str_modemClose[] __asm__("s_0833f6f4");
extern const char msg_nameTooLong[] __asm__("s_0833f700");
extern const char msg_initFailed[] __asm__("s_0833f73c");
extern const char msg_callFailed[] __asm__("s_0833f794");
extern const char msg_timeout[] __asm__("s_0833f7dc");
extern const char msg_sendFailed[] __asm__("s_0833f828");
extern const char msg_badGcf[] __asm__("s_0833f870");
extern const char msg_getIdentFailed[] __asm__("s_0833f8c4");
extern const char msg_resultIdFailed[] __asm__("s_0833f928");
extern const char id_result[] __asm__("s_0833b794");

int PCtrl_PhoneModemClose_Call(struct PCtrl *m, struct PCtrl_inst *pInstData)
{
    struct SysCallResp sc;
    char name[64];
    struct PhoneModemClose_resp resp;
    int ret = 1;
    unsigned int len;

    memset(&sc, 0, sizeof(sc));
    name[0] = empty[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m != 0) {
        if (pInstData == 0)
            CDispatcher_SendError2Router(m->owner, msg_badInstData);
        else {
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            resp.owner = m->owner;
            resp.result = 0;
            len = StarRec_PAL_strlen(pInstData->name);
            if (len + StarRec_PAL_strlen(str_modemClose) > 63)
                CDispatcher_SendError2Router(m->owner, msg_nameTooLong);
            else {
                StarRec_PAL_strcpy(name, pInstData->name);
                StarRec_PAL_strcat(name, str_modemClose);
                if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, name, 0, 0, &resp,
                                                   sPCtrl_PhoneModemClose_respDataDecompFunc) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_initFailed);
                else {
                    switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
                    case 0:
                        if (resp.result == 1)
                            ret = 0;
                        else
                            CDispatcher_SendError2Router(m->owner, msg_callFailed);
                        break;
                    case 4:
                        CDispatcher_SendError2Router(m->owner, msg_timeout);
                        break;
                    default:
                        CDispatcher_SendError2Router(m->owner, msg_sendFailed);
                    }
                }
            }
        }
    }
    return ret;
}

int sPCtrl_PhoneModemClose_respDataDecompFunc(void *gcf, struct PhoneModemClose_resp *resp)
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
        CDispatcher_SendError2Router(resp->owner, msg_badGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_getIdentFailed);
    } else if (PCtrl_GetPhoneResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
