/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x18 - 0x0c];
    char router[1];
};

struct SysCallResp {
    char data[0x18];
};

struct BssOppOpen_resp {
    void *owner;
    int handle;
    int result;
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int BssOpp_fromStr(const char *s, int *out) __asm__("FUN_0804fdd4");
int sVcard_BssOppOpen_respDataDecompFunc(void *pRespGCFStruct, struct BssOppOpen_resp *pResp)
    __asm__("FUN_0804e4cc");
int VCard_BssOppOpen_Call(struct VCard *v, int *pSvcHandle) __asm__("FUN_0804e3ec");

extern const char msg_badSvcHandle[] __asm__("s_08244874");
extern const char str_oppOpen[] __asm__("s_082448b0");
extern const char msg_initFailed[] __asm__("s_082448c0");
extern const char msg_callFailed[] __asm__("s_08244910");
extern const char msg_timeout[] __asm__("s_0824494c");
extern const char msg_sendFailed[] __asm__("s_08244988");
extern const char msg_badParam[] __asm__("s_082449cc");
extern const char key_result[] __asm__("s_082447b8");
extern const char msg_getResultFailed[] __asm__("s_08244a18");
extern const char msg_resultIdFailed[] __asm__("s_08244a68");
extern const char key_handle[] __asm__("s_08244ab0");
extern const char msg_getHandleFailed[] __asm__("s_08244ab8");

int VCard_BssOppOpen_Call(struct VCard *v, int *pSvcHandle)
{
    struct BssOppOpen_resp resp;
    struct SysCallResp sc = {0};
    int ret = 0;

    if (v != 0) {
        if (pSvcHandle == 0)
            CDispatcher_SendError2Router(v->owner, msg_badSvcHandle);
        else {
            resp.handle = -1;
            resp.result = 1;
            resp.owner = v->owner;
            ret = SysCallMgr_InitSysCallRespData(&sc, v->router, str_oppOpen, 0, 0, &resp,
                                                 sVcard_BssOppOpen_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(v->owner, msg_initFailed);
            else {
                ret = SysCallMgr_Send(v->sysCallMgr, &sc, 10);
                switch (ret) {
                case 0:
                    if (resp.result == 0)
                        *pSvcHandle = resp.handle;
                    else {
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
    }
    return ret;
}

int sVcard_BssOppOpen_respDataDecompFunc(void *pRespGCFStruct, struct BssOppOpen_resp *pResp)
{
    int *handle = 0;
    int ret = 0;
    int busy;

    asm ("" : "=r" (busy));
    const char *result = 0;

    if (pResp == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pResp->owner, msg_badParam);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_getResultFailed);
    } else if (BssOpp_fromStr(result, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_resultIdFailed);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_getHandleFailed);
    } else {
        pResp->handle = *handle;
        asm volatile ("" : : "r" (busy));
    }
    return ret;
}
