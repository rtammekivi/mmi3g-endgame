/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x18 - 0x0c];
    char router[0x58 - 0x18];
    char daName[1];
};

struct SysCallResp {
    char data[0x18];
};

struct VCardReq {
    void *owner;
    const char *value;
};

struct VCardResp {
    void *owner;
    int result;
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sVCard_DASetParameter_callDataCompFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0804f804");
int sVCard_DASetParameter_respDataDecompFunc(void *pRespGCFStruct, struct VCardResp *pResp) __asm__("FUN_0804f860");

extern const char str_empty[] __asm__("d_08244500");
extern const char msg_badBdAddr[] __asm__("s_082467c8");
extern const char str_sysCall[] __asm__("s_08246804");
extern const char msg_nameTooLong[] __asm__("s_08246814");
extern const char msg_initFailed[] __asm__("s_0824684c");
extern const char msg_callFailed[] __asm__("s_082468a0");
extern const char msg_timeout[] __asm__("s_082468d4");
extern const char msg_sendFailed[] __asm__("s_08246908");

int VCard_DASetParameter_Call(struct VCard *v, const char *pBdAddr) __asm__("FUN_0804f69c");

int VCard_DASetParameter_Call(struct VCard *v, const char *pBdAddr)
{
    char name[64];
    struct SysCallResp sc;
    struct VCardReq req;
    struct VCardResp resp;
    int ret;

    name[0] = str_empty[0];
    memset(name + 1, 0, sizeof(name) - 1);
    memset(&sc, 0, sizeof(sc));
    if (v == 0)
        ret = 2;
    else if (pBdAddr == 0) {
        ret = 2;
        CDispatcher_SendError2Router(v->owner, msg_badBdAddr);
    } else {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        req.value = pBdAddr;
        req.owner = v->owner;
        resp.result = 1;
        resp.owner = v->owner;
        if (StarRec_PAL_strlen(v->daName) + StarRec_PAL_strlen(str_sysCall) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(v->owner, msg_nameTooLong);
        } else {
            StarRec_PAL_strcpy(name, v->daName);
            StarRec_PAL_strcat(name, str_sysCall);
            ret = SysCallMgr_InitSysCallRespData(&sc, v->router, name, &req, sVCard_DASetParameter_callDataCompFunc,
                                                 &resp, sVCard_DASetParameter_respDataDecompFunc);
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
    }
    return ret;
}
