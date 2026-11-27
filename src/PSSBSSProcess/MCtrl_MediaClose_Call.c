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

struct MediaClose_resp {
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
extern const char str_pad[] __asm__("d_0839714a");
int sMCtrl_MediaClose_respDataDecompFunc(void *gcf, struct MediaClose_resp *resp) __asm__("FUN_0822daec");
int MCtrl_MediaClose_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822d990");

extern const char msg_badInst[] __asm__("s_08397608");
extern const char str_close[] __asm__("s_08397640");
extern const char msg_nameTooLong[] __asm__("s_08397648");
extern const char msg_initFailed[] __asm__("s_0839767c");
extern const char msg_callFailed[] __asm__("s_083976cc");
extern const char msg_timeout[] __asm__("s_08397708");
extern const char msg_sendFailed[] __asm__("s_08397744");

int MCtrl_MediaClose_Call(struct MCtrl *m, struct MCtrl_inst *inst)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    char name[64];
    struct MediaClose_resp resp;

    name[0] = str_pad[2];
    memset(name + 1, 0, 63);
    if (m != 0) {
        if (inst == 0)
            CDispatcher_SendError2Router(m->owner, msg_badInst);
        else {
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            resp.owner = m->owner;
            resp.result = 0;
            if (StarRec_PAL_strlen(inst->name) + StarRec_PAL_strlen(str_close) > 63)
                CDispatcher_SendError2Router(m->owner, msg_nameTooLong);
            else {
                StarRec_PAL_strcpy(name, inst->name);
                StarRec_PAL_strcat(name, str_close);
                if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, name, 0, 0, &resp,
                                                   sMCtrl_MediaClose_respDataDecompFunc) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_initFailed);
                else {
                    switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
                    case 0:
                        if (resp.result != 1)
                            CDispatcher_SendError2Router(m->owner, msg_callFailed);
                        else
                            ret = 0;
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
