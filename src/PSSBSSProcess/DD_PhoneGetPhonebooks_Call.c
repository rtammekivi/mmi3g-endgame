/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[52 - 0x0c];
    char prefix[0x5b0 - 52];
    char router[1];
};

struct DD_phonebooksResp {
    void *owner;
    void *phonebooks;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDeviceData_CreateSysCallName(struct DD *m, const char *pPrefix, const char *pSysCall, char *completeSysCall) __asm__("FUN_08083cb0");
int sDD_PhoneGetPhonebooks_respDataDecompFunc(void *gcf, struct DD_phonebooksResp *resp) __asm__("FUN_08084220");

extern const char msg_badPhonebooks[] __asm__("s_08291470");
extern const char msg_badResult[] __asm__("s_082914b0");
extern const char str_sysCall[] __asm__("s_082914f0");
extern const char msg_initFailed[] __asm__("s_08291500");
extern const char msg_timeout[] __asm__("s_08291558");
extern const char msg_sendFailed[] __asm__("s_0829158c");

int DD_PhoneGetPhonebooks_Call(struct DD *m, void *phonebooks, int *pResult) __asm__("FUN_0808410c");

int DD_PhoneGetPhonebooks_Call(struct DD *m, void *phonebooks, int *pResult)
{
    struct DD_phonebooksResp resp;
    struct SysCallResp sc = {0};
    char name[64];
    int ret = 0;

    if (m == 0)
        ret = 2;
    else if (phonebooks == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badPhonebooks);
    } else if (pResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else {
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        resp.phonebooks = phonebooks;
        resp.result = 0;
        resp.owner = m->owner;
        ret = sDeviceData_CreateSysCallName(m, m->prefix, str_sysCall, name);
        if (ret == 0) {
            ret = SysCallMgr_InitSysCallRespData(&sc, m->router, name, 0, 0, &resp,
                                                 sDD_PhoneGetPhonebooks_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 120);
                switch (ret) {
                case 0:
                    *pResult = resp.result;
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
    return ret;
}
