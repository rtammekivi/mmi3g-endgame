/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0xbc - 0x0c];
    char router[1];
};

struct SysCallResp {
    char data[0x18];
};

struct VCardDynReq {
    void *owner;
    int value;
};

struct VCardDynResp {
    void *owner;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sVCardDyn_BssOppServerDisconnect_callDataCompFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_080a060c");
int sVCardDyn_BssOppServerDisconnect_respDataDecompFunc(void *pRespGCFStruct, struct VCardDynResp *pResp)
    __asm__("FUN_080a0668");
int VCardDyn_BssOppServerDisconnect_Call(struct VCardDyn *v, int value) __asm__("FUN_080a0538");

extern const char str_disconnect[] __asm__("s_082bbf48");
extern const char msg_initFailed[] __asm__("s_082bbf64");
extern const char msg_callFailed[] __asm__("s_082bbfc4");
extern const char msg_timeout[] __asm__("s_082bc01c");
extern const char msg_sendFailed[] __asm__("s_082bc074");

int VCardDyn_BssOppServerDisconnect_Call(struct VCardDyn *v, int value)
{
    struct SysCallResp sc = {0};
    struct VCardDynResp resp;
    struct VCardDynReq req;
    int ret = 0;

    if (v != 0) {
        req.value = value;
        req.owner = v->owner;
        resp.result = 2;
        resp.owner = v->owner;
        ret = SysCallMgr_InitSysCallRespData(&sc, v->router, str_disconnect, &req,
                                             sVCardDyn_BssOppServerDisconnect_callDataCompFunc, &resp,
                                             sVCardDyn_BssOppServerDisconnect_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(v->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(v->sysCallMgr, &sc, 10);
            switch (ret) {
            case 0:
                if (resp.result != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(v->owner, msg_callFailed);
                }
                break;
            case 4:
                CDispatcher_SendError2Router(v->owner, msg_timeout);
                break;
            default:
                CDispatcher_SendError2Router(v->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
