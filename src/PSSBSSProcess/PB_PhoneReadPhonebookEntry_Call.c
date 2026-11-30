/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[0x2b8 - 0x20];
    char phonePrefix[1];
};

struct PB_readEntryReq {
    int type;
    int first;
    int last;
};

struct PB_entryResp {
    void **ppEntries;
    long *pNumOfEntries;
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
int sPB_PhoneReadPhonebookEntry_callDataComposeFunc(void *gcf, void *data) __asm__("FUN_08059058");
int sPB_PhoneReadPhonebookEntry_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080590e4");

extern const char d_0825213b[] __asm__("d_0825213b");
extern const char msg_badEntries[] __asm__("s_08252e04");
extern const char msg_badNum[] __asm__("s_08252e44");
extern const char msg_badResult[] __asm__("s_082529e4");
extern const char str_sysCall[] __asm__("s_08252e88");
extern const char msg_tooLong[] __asm__("s_08252e9c");
extern const char msg_initFailed[] __asm__("s_08252ef8");
extern const char msg_timeout[] __asm__("s_08252f54");
extern const char msg_sendFailed[] __asm__("s_08252f8c");

int PB_PhoneReadPhonebookEntry_Call(struct PB *m, int type, int first, int last, void **ppPBEntries,
                                    long *pNumOfEntries, int *pPhoneResult) __asm__("FUN_08058ec4");

int PB_PhoneReadPhonebookEntry_Call(struct PB *m, int type, int first, int last, void **ppPBEntries,
                                    long *pNumOfEntries, int *const pPhoneResult)
{
    struct PB_readEntryReq req;
    struct PB_entryResp resp;
    struct SysCallResp sc = {0};
    char name[64];
    int ret = 0;

    name[0] = d_0825213b[1];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (ppPBEntries == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badEntries);
    } else if (pNumOfEntries == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badNum);
    } else if (pPhoneResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else {
        *pNumOfEntries = 0;
        *ppPBEntries = 0;
        resp.result = ret;
        resp.ppEntries = ppPBEntries;
        req.first = first;
        req.last = last;
        resp.pNumOfEntries = pNumOfEntries;
        req.type = type;
        if (StarRec_PAL_strlen(m->phonePrefix) + StarRec_PAL_strlen(str_sysCall) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->phonePrefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req,
                                               sPB_PhoneReadPhonebookEntry_callDataComposeFunc, &resp,
                                               sPB_PhoneReadPhonebookEntry_respDataDecompFunc) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
                switch (ret) {
                case 0:
                    *pPhoneResult = resp.result;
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
