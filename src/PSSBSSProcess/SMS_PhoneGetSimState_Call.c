/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x1c - 0x0c];
    char router[1];
};

struct SMS_simStateResp {
    int result;
    int state;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sSMS_CreateSysCallName(struct SMS *m, const char *pPrefix, const char *pSysCall, char *completeSysCall) __asm__("FUN_08094efc");
int sSMS_PhoneGetSimState_respDataDecompFunc(void *gcf, struct SMS_simStateResp *resp) __asm__("FUN_08095ea0");

extern const char d_082aa541[] __asm__("d_082aa541");
extern const char msg_badDevice[] __asm__("s_082ab6b8");
extern const char msg_badState[] __asm__("s_082ab6fc");
extern const char str_sysCall[] __asm__("s_082ab738");
extern const char msg_initFailed[] __asm__("s_082ab748");
extern const char msg_timeout[] __asm__("s_082ab79c");
extern const char msg_sendFailed[] __asm__("s_082ab7d0");

int SMS_PhoneGetSimState_Call(struct SMS *m, const char *device, int *pSimState) __asm__("FUN_08095d7c");

int SMS_PhoneGetSimState_Call(struct SMS *m, const char *device, int *pSimState)
{
    struct SysCallResp sc = {0};
    char name[64];
    struct SMS_simStateResp resp;
    int ret = 0;

    name[0] = d_082aa541[3];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 1;
    else if (device == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badDevice);
    } else if (pSimState == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badState);
    } else {
        resp.result = 0;
        resp.state = 0;
        ret = sSMS_CreateSysCallName(m, device, str_sysCall, name);
        if (ret == 0) {
            ret = SysCallMgr_InitSysCallRespData(&sc, m->router, name, 0, 0, &resp,
                                                 sSMS_PhoneGetSimState_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 120);
                switch (ret) {
                case 0:
                    if (resp.result == 1)
                        *pSimState = resp.state;
                    else
                        ret = 1;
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
