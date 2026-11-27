/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    char pad0[4];
    char name[0x44 - 4];
    int mediaType;
    char pad48[4];
    int codecType;
    char pad50[0x16c - 0x50];
    int a2dpHandle;
    int avrcpHandle;
    char pad174[0x17c - 0x174];
    int output;
    char pad180[0x18c - 0x180];
    char addr[0x14];
};

struct MCtrl_svc {
    int f0;
    const char *router;
};

struct MCtrl {
    void *owner;
    struct MCtrl_svc *svc;
    char pad8[0x18 - 8];
    void *sysCallMgr;
};

struct SysCallResp {
    char data[0x18];
};

struct MediaOpen_req {
    void *owner;
    int stream_handle;
    int rc_handle;
    int mediaType;
    char *device;
    int codecType;
    int output;
};

struct MediaOpen_resp {
    void *owner;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *memset(void *d, int c, unsigned n);
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sMCtrl_MediaOpen_callDataComposeFunc(void *gcf, struct MediaOpen_req *req) __asm__("FUN_0822d7ec");
int sMCtrl_MediaOpen_respDataDecompFunc(void *gcf, struct MediaOpen_resp *resp) __asm__("FUN_0822d900");
int MCtrl_MediaOpen_Call(struct MCtrl *m, struct MCtrl_inst *inst, int flag) __asm__("FUN_0822d640");

extern const char str_open[] __asm__("s_0839718c");
extern const char msg_badInst[] __asm__("s_08397194");
extern const char str_openAlt[] __asm__("s_083971cc");
extern const char msg_nameTooLong[] __asm__("s_083971d4");
extern const char msg_initFailed[] __asm__("s_08397208");
extern const char msg_callFailed[] __asm__("s_08397258");
extern const char msg_timeout[] __asm__("s_08397294");
extern const char msg_sendFailed[] __asm__("s_083972d0");

int MCtrl_MediaOpen_Call(struct MCtrl *m, struct MCtrl_inst *inst, int flag)
{
    int ret = 1;
    struct MediaOpen_req req;
    struct SysCallResp sc = {0};
    char name[64] = "";
    struct MediaOpen_resp resp;
    const char *suffix = str_open;

    if (m != 0) {
        if (inst == 0)
            CDispatcher_SendError2Router(m->owner, msg_badInst);
        else {
            if (flag != 0)
                suffix = str_openAlt;
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = m->owner;
            req.stream_handle = inst->a2dpHandle;
            req.rc_handle = inst->avrcpHandle;
            req.mediaType = inst->mediaType;
            req.device = inst->addr;
            req.codecType = inst->codecType;
            req.output = inst->output;
            resp.owner = m->owner;
            resp.result = 0;
            if (StarRec_PAL_strlen(inst->name) + StarRec_PAL_strlen(suffix) > 63)
                CDispatcher_SendError2Router(m->owner, msg_nameTooLong);
            else {
                StarRec_PAL_strcpy(name, inst->name);
                StarRec_PAL_strcat(name, suffix);
                if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, name, &req,
                                                   sMCtrl_MediaOpen_callDataComposeFunc, &resp,
                                                   sMCtrl_MediaOpen_respDataDecompFunc) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_initFailed);
                else {
                    switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
                    case 0:
                        if (resp.result == 1)
                            ret = 0;
                        else
                            CDispatcher_SendError2Router(m->owner, msg_callFailed);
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
    }
    return ret;
}
