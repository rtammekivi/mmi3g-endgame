/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x18 - 0x0c];
    char router[1];
};

struct VCard_acceptReq {
    void *owner;
    int handle;
    char address[20];
};

struct VCard_acceptResp {
    void *owner;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sVCard_BssOppAccept_callDataCompFunc(void *gcf, void *req) __asm__("FUN_0804e918");
int sVCard_BssOppAccept_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_0804e9a4");

extern const char msg_badAddress[] __asm__("s_08244ee0");
extern const char str_sysCall[] __asm__("s_08244f18");
extern const char msg_initFailed[] __asm__("s_08244f28");
extern const char msg_callFailed[] __asm__("s_08244f7c");
extern const char msg_timeout[] __asm__("s_08244fbc");
extern const char msg_sendFailed[] __asm__("s_08244ffc");

int VCard_BssOppAccept_Call(struct VCard *p, int handle, const char *address) __asm__("FUN_0804e81c");

int VCard_BssOppAccept_Call(struct VCard *p, int handle, const char *address)
{
    struct VCard_acceptReq req;
    struct SysCallResp sc = {0};
    struct VCard_acceptResp resp;
    int ret = 0;

    if (p != 0) {
        if (address == 0)
            CDispatcher_SendError2Router(p->owner, msg_badAddress);
        else {
            StarRec_PAL_strcpy(req.address, address);
            req.handle = handle;
            req.owner = p->owner;
            resp.result = 1;
            resp.owner = p->owner;
            ret = SysCallMgr_InitSysCallRespData(&sc, p->router, str_sysCall, &req,
                                                 sVCard_BssOppAccept_callDataCompFunc, &resp,
                                                 sVCard_BssOppAccept_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                ret = SysCallMgr_Send(p->sysCallMgr, &sc, 10);
                switch (ret) {
                case 0:
                    if (resp.result != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(p->owner, msg_callFailed);
                    }
                    break;
                case 4:
                    CDispatcher_SendError2Router(p->owner, msg_timeout);
                    break;
                default:
                    CDispatcher_SendError2Router(p->owner, msg_sendFailed);
                }
            }
        }
    }
    return ret;
}
