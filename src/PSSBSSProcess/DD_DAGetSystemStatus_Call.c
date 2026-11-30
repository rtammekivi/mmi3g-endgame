/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[0x5f0 - 0x5b0];
    char prefix[1];
};

struct DD_systemStatusResp {
    void *owner;
    int status;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDD_DAGetSystemStatus_respDataDecompFunc(void *gcf, struct DD_systemStatusResp *resp) __asm__("FUN_08086f28");

extern const char d_08290d14[] __asm__("d_08290d14");
extern const char msg_badStatus[] __asm__("s_08294a38");
extern const char str_sysCall[] __asm__("s_08294a74");
extern const char msg_tooLong[] __asm__("s_08294a88");
extern const char msg_initFailed[] __asm__("s_08294ae4");
extern const char msg_timeout[] __asm__("s_08294b38");
extern const char msg_sendFailed[] __asm__("s_08294b88");

int DD_DAGetSystemStatus_Call(struct DD *m, int *pStatus) __asm__("FUN_08086de0");

int DD_DAGetSystemStatus_Call(struct DD *m, int *pStatus)
{
    struct SysCallResp sc;
    char name[64];
    struct DD_systemStatusResp resp;
    int ret = 1;

    memset(&sc, 0, sizeof(sc));
    name[0] = d_08290d14[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m != 0) {
        if (pStatus == 0)
            CDispatcher_SendError2Router(m->owner, msg_badStatus);
        else if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 63)
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            resp.owner = m->owner;
            resp.status = 0;
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, 0, 0, &resp,
                                               sDD_DAGetSystemStatus_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
                case 0:
                    *pStatus = resp.status;
                    ret = 0;
                    break;
                case 4:
                    CDispatcher_SendError2Router(m->owner, msg_timeout);
                    break;
                default:
                    CDispatcher_SendError2Router(m->owner, msg_sendFailed);
                }
        }
    }
    return ret;
}
