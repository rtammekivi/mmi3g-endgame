/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x7c - 0x0c];
    char prefix[0xbc - 0x7c];
    char router[1];
};

struct VCardReq {
    void *owner;
    long on;
};

struct VCardResp {
    void *owner;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sVCardDyn_DAFlowControl_CallDataComposeFunc(void *gcf, struct VCardReq *req) __asm__("FUN_0809fe90");
int sVCardDyn_DAFlowControl_respDataDecompFunc(void *gcf, struct VCardResp *resp) __asm__("FUN_0809ff1c");

extern const char d_082b80a2[] __asm__("d_082b80a2");
extern const char str_sysCall[] __asm__("s_082bb19c");
extern const char msg_tooLong[] __asm__("s_082b8778");
extern const char msg_initFailed[] __asm__("s_082bb1ac");
extern const char msg_timeout[] __asm__("s_082bb204");
extern const char msg_sendFailed[] __asm__("s_082bb238");

int VCardDyn_DAFlowControl_Call(struct VCard *m, long on) __asm__("FUN_0809fd38");

int VCardDyn_DAFlowControl_Call(struct VCard *m, long on)
{
    struct SysCallResp sc;
    char name[64];
    struct VCardReq req;
    struct VCardResp resp;
    int ret = 1;

    memset(&sc, 0, sizeof(sc));
    name[0] = d_082b80a2[2];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m != 0) {
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 63)
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = m->owner;
            req.on = on;
            resp.owner = m->owner;
            resp.result = ret;
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sVCardDyn_DAFlowControl_CallDataComposeFunc,
                                               &resp, sVCardDyn_DAFlowControl_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
                case 0:
                    if (resp.result == 0)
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
    }
    return ret;
}
