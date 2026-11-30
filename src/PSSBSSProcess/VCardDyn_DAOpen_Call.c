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
    const char *commInstName;
    long handle;
    const char *service;
};

struct VCardResp {
    void *owner;
    int result;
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
int sVCardDyn_DAOpen_callDataCompFunc(void *gcf, struct VCardReq *req) __asm__("FUN_0809eb68");
int sVCardDyn_DAOpen_respDataDecompFunc(void *gcf, struct VCardResp *resp) __asm__("FUN_0809ec14");

extern const char d_082b80a2[] __asm__("d_082b80a2");
extern const char msg_badCommInstName[] __asm__("s_082b8704");
extern const char msg_badService[] __asm__("s_082b873c");
extern const char str_sysCall[] __asm__("s_082b8770");
extern const char msg_tooLong[] __asm__("s_082b8778");
extern const char msg_initFailed[] __asm__("s_082b87a8");
extern const char msg_failed[] __asm__("s_082b87f4");
extern const char msg_timeout[] __asm__("s_082b8820");
extern const char msg_sendFailed[] __asm__("s_082b884c");

int VCardDyn_DAOpen_Call(struct VCard *m, const char *pCommInstName, long handle, const char *pService) __asm__("FUN_0809ea00");

int VCardDyn_DAOpen_Call(struct VCard *m, const char *pCommInstName, long handle, const char *pService)
{
    struct VCardReq req;
    struct SysCallResp sc;
    char name[64];
    struct VCardResp resp;
    int ret;

    memset(&sc, 0, sizeof(sc));
    name[0] = d_082b80a2[2];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (pCommInstName == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badCommInstName);
    } else if (pService == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badService);
    } else {
        req.owner = m->owner;
        req.commInstName = pCommInstName;
        req.handle = handle;
        req.service = pService;
        resp.result = 1;
        resp.owner = m->owner;
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            ret = SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sVCardDyn_DAOpen_callDataCompFunc,
                                                 &resp, sVCardDyn_DAOpen_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
                switch (ret) {
                case 0:
                    if (resp.result != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_failed);
                    }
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
