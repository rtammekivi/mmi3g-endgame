/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[0x2b8 - 0x20];
    char phonePrefix[1];
};

struct PB_phonebooksResp {
    void *owner;
    void *ppPhonePhonebooks;
    void *pNumOfPhonePhonebooks;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sPB_PhoneGetPhonebooks_respDataDecompFunc(void *pRespGCFStruct, void *pData) __asm__("FUN_08058d60");

extern const char d_0825213b[] __asm__("d_0825213b");
extern const char msg_badPhonebooks[] __asm__("s_08252950");
extern const char msg_badNum[] __asm__("s_08252998");
extern const char msg_badResult[] __asm__("s_082529e4");
extern const char str_sysCall[] __asm__("s_08252a24");
extern const char msg_tooLong[] __asm__("s_08252a34");
extern const char msg_initFailed[] __asm__("s_08252a88");
extern const char msg_timeout[] __asm__("s_08252ae0");
extern const char msg_sendFailed[] __asm__("s_08252b14");

int PB_PhoneGetPhonebooks_Call(struct PB *m, void *ppPhonePhonebooks, void *pNumOfPhonePhonebooks, int *pPhoneResult)
    __asm__("FUN_08058be0");

int PB_PhoneGetPhonebooks_Call(struct PB *m, void *ppPhonePhonebooks, void *pNumOfPhonePhonebooks, int *pPhoneResult)
{
    struct PB_phonebooksResp resp;
    struct SysCallResp sc = {0};
    char name[128];
    int ret = 0;

    name[0] = d_0825213b[1];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (ppPhonePhonebooks == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badPhonebooks);
    } else if (pNumOfPhonePhonebooks == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badNum);
    } else if (pPhoneResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else {
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        resp.ppPhonePhonebooks = ppPhonePhonebooks;
        resp.pNumOfPhonePhonebooks = pNumOfPhonePhonebooks;
        resp.result = ret;
        resp.owner = m->owner;
        if (StarRec_PAL_strlen(m->phonePrefix) + StarRec_PAL_strlen(str_sysCall) > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->phonePrefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, 0, 0, &resp,
                                               sPB_PhoneGetPhonebooks_respDataDecompFunc) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 30);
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
