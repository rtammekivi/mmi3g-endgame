/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x1c - 0x0c];
    char router[0xc4 - 0x1c];
    char prefix[1];
};

struct SMS_readStoragesResp {
    void *owner;
    void **ppReadStorageList;
    int *pNumReadStorages;
    void **ppWriteStorageList;
    int *pNumWriteStorages;
    void **ppReceiveStorageList;
    int *pNumReceiveStorages;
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
int sSMS_PhoneSMSReadStorages_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080951b8");

extern const char d_082aa541[] __asm__("d_082aa541");
extern const char msg_badReadList[] __asm__("s_082aa5c4");
extern const char msg_badNumRead[] __asm__("s_082aa60c");
extern const char msg_badWriteList[] __asm__("s_082aa654");
extern const char msg_badNumWrite[] __asm__("s_082aa6a0");
extern const char msg_badReceiveList[] __asm__("s_082aa6e8");
extern const char msg_badNumReceive[] __asm__("s_082aa734");
extern const char msg_badResult[] __asm__("s_082aa780");
extern const char str_sysCall[] __asm__("s_082aa7c4");
extern const char msg_tooLong[] __asm__("s_082aa7d8");
extern const char msg_initFailed[] __asm__("s_082aa834");
extern const char msg_timeout[] __asm__("s_082aa88c");
extern const char msg_sendFailed[] __asm__("s_082aa8c4");

int SMS_PhoneSMSReadStorages_Call(struct SMS *m, void **ppReadStorageList, int *pNumReadStorages,
                                  void **ppWriteStorageList, int *pNumWriteStorages, void **ppReceiveStorageList,
                                  int *pNumReceiveStorages, int *pPhoneResult) __asm__("FUN_08094fbc");

int SMS_PhoneSMSReadStorages_Call(struct SMS *m, void **ppReadStorageList, int *pNumReadStorages,
                                  void **ppWriteStorageList, int *const pNumWriteStorages,
                                  void **const ppReceiveStorageList, int *const pNumReceiveStorages,
                                  int *const pPhoneResult)
{
    struct SMS_readStoragesResp resp;
    struct SysCallResp sc;
    char name[128];
    int ret = 0;

    memset(&sc, 0, sizeof(sc));
    name[0] = d_082aa541[3];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (ppReadStorageList == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badReadList);
    } else if (pNumReadStorages == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badNumRead);
    } else if (ppWriteStorageList == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badWriteList);
    } else if (pNumWriteStorages == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badNumWrite);
    } else if (ppReceiveStorageList == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badReceiveList);
    } else if (pNumReceiveStorages == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badNumReceive);
    } else if (pPhoneResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else {
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        resp.owner = m->owner;
        resp.ppReadStorageList = ppReadStorageList;
        resp.pNumReadStorages = pNumReadStorages;
        resp.ppWriteStorageList = ppWriteStorageList;
        resp.pNumWriteStorages = pNumWriteStorages;
        resp.ppReceiveStorageList = ppReceiveStorageList;
        resp.pNumReceiveStorages = pNumReceiveStorages;
        resp.result = 0;
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, 0, 0, &resp,
                                               sSMS_PhoneSMSReadStorages_respDataDecompFunc) != 0) {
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
