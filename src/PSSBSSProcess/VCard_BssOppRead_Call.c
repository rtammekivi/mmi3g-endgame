/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x18 - 0x0c];
    char router[1];
};

struct VCard_readReq {
    void *owner;
    int handle;
};

struct VCard_readResp {
    void *owner;
    void *order;
    int result;
    void **data;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sVCard_BssOppRead_callDataCompFunc(void *gcf, void *req) __asm__("FUN_0804f4d0");
int sVCard_BssOppRead_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_0804f560");

extern const char msg_badCodec[] __asm__("s_08246330");
extern const char msg_badOrder[] __asm__("s_08246368");
extern const char msg_badData[] __asm__("s_082463a0");
extern const char str_sysCall[] __asm__("s_082463d8");
extern const char msg_initFailed[] __asm__("s_082463e8");
extern const char msg_callFailed[] __asm__("s_08246438");
extern const char msg_timeout[] __asm__("s_08246474");
extern const char msg_sendFailed[] __asm__("s_082464b0");

int VCard_BssOppRead_Call(struct VCard *p, int handle, void *codec, void *order, void **data) __asm__("FUN_0804f3bc");

int VCard_BssOppRead_Call(struct VCard *p, int handle, void *codec, void *order, void **data)
{
    int ret = 1;
    struct VCard_readReq req;
    struct VCard_readResp resp;
    struct SysCallResp sc = {0};

    if (p != 0) {
        if (codec == 0)
            CDispatcher_SendError2Router(p->owner, msg_badCodec);
        else if (order == 0)
            CDispatcher_SendError2Router(p->owner, msg_badOrder);
        else if (data == 0)
            CDispatcher_SendError2Router(p->owner, msg_badData);
        else {
            req.owner = p->owner;
            resp.owner = p->owner;
            resp.result = 2;
            req.handle = handle;
            resp.data = data;
            resp.order = order;
            if (SysCallMgr_InitSysCallRespData(&sc, p->router, str_sysCall, &req,
                                               sVCard_BssOppRead_callDataCompFunc, &resp,
                                               sVCard_BssOppRead_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 10)) {
                case 0:
                    if (resp.result == 0)
                        ret = resp.result;
                    else
                        CDispatcher_SendError2Router(p->owner, msg_callFailed);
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
