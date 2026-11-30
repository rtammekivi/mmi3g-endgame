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
    const char *key;
    long complete;
    const char *type;
    char **params;
    char **values;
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
int sVCardDyn_DAExportVCard_callDataCompFunc(void *gcf, struct VCardReq *req) __asm__("FUN_0809f9c8");
int sVCardDyn_DAExportVCard_respDataDecompFunc(void *gcf, struct VCardResp *resp) __asm__("FUN_0809fbe4");

extern const char d_082b80a2[] __asm__("d_082b80a2");
extern const char msg_badType[] __asm__("s_082ba9d4");
extern const char msg_badKey[] __asm__("s_082baa04");
extern const char str_sysCall[] __asm__("s_082baa40");
extern const char msg_tooLong[] __asm__("s_082baa50");
extern const char msg_initFailed[] __asm__("s_082baa8c");
extern const char msg_failed[] __asm__("s_082baae4");
extern const char msg_timeout[] __asm__("s_082bab18");
extern const char msg_sendFailed[] __asm__("s_082bab4c");

int VCardDyn_DAExportVCard_Call(struct VCard *m, const char *pType, const char *pKey, long complete, char **params,
                                char **values) __asm__("FUN_0809f850");

int VCardDyn_DAExportVCard_Call(struct VCard *m, const char *pType, const char *pKey, long complete, char **params,
                                char **values)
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
    else if (pType == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (pKey == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badKey);
    } else {
        req.owner = m->owner;
        req.key = pKey;
        req.complete = complete;
        req.type = pType;
        req.params = params;
        req.values = values;
        resp.result = 1;
        resp.owner = m->owner;
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            ret = SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sVCardDyn_DAExportVCard_callDataCompFunc,
                                                 &resp, sVCardDyn_DAExportVCard_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 300);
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
