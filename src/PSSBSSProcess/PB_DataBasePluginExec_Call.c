/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad04[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[1];
};

struct PB_pluginExecReq {
    void *owner;
    int handle;
    int id;
    int cmd;
    void *paramList;
};

struct PB_pluginExecResp {
    void *owner;
    void *resultList;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sPB_DataBasePluginExec_CallDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0805b3e0");
int sPB_DataBasePluginExec_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_0805b54c");

extern const char msg_badParamList[] __asm__("s_08255f38");
extern const char msg_badResultList[] __asm__("s_08255f78");
extern const char str_sysCall[] __asm__("s_08255fb8");
extern const char msg_initFailed[] __asm__("s_08255fcc");
extern const char msg_timeout[] __asm__("s_08256024");
extern const char msg_sendFailed[] __asm__("s_08256058");

int PB_DataBasePluginExec_Call(struct Phonebook *m, int handle, int id, int cmd, void *pParamList,
                               void *pResultList) __asm__("FUN_0805b2c4");

int PB_DataBasePluginExec_Call(struct Phonebook *m, int handle, int id, int cmd, void *const pParamList,
                               void *const pResultList)
{
    struct PB_pluginExecReq req;
    struct PB_pluginExecResp resp;
    struct SysCallResp sc;
    int ret = 0;

    memset(&sc, 0, sizeof(sc));
    if (m == 0)
        ret = 2;
    else if (pParamList == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badParamList);
    } else if (pResultList == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResultList);
    } else {
        req.owner = m->owner;
        req.handle = handle;
        req.cmd = cmd;
        req.id = id;
        req.paramList = pParamList;
        resp.owner = m->owner;
        resp.resultList = pResultList;
        resp.result = 0;
        ret = SysCallMgr_InitSysCallRespData(&sc, m->router, str_sysCall, &req,
                                             sPB_DataBasePluginExec_CallDataComposeFunc, &resp,
                                             sPB_DataBasePluginExec_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(m->sysCallMgr, &sc, 1200);
            switch (ret) {
            case 0:
                if (resp.result != 1)
                    ret = 1;
                break;
            case 4:
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_timeout);
                break;
            default:
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
