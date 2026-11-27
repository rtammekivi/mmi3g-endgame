/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl_svc {
    int f0;
    const char *router;
};

struct DCtrl {
    void *owner;
    struct DCtrl_svc *svc;
    char pad8[0x48 - 8];
    void *sysCallMgr;
};

struct DCtrl_comp {
    int f0;
    char name[0x40];
    char btAddress[0x14];
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n);
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDCtrl_VCardClose_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080b6684");
int DCtrl_VCardClose_Call(struct DCtrl *d, struct DCtrl_comp *comp) __asm__("FUN_080b6544");

extern const char str_empty[] __asm__("d_082d5026+2");
extern const char msg_badComp[] __asm__("s_082d55c0");
extern const char str_close[] __asm__("s_082d5228");
extern const char msg_nameTooLong[] __asm__("s_082d55f8");
extern const char msg_initFailed[] __asm__("s_082d563c");
extern const char msg_callFailed[] __asm__("s_082d568c");
extern const char msg_timeout[] __asm__("s_082d56c8");
extern const char msg_sendFailed[] __asm__("s_082d56f8");

int DCtrl_VCardClose_Call(struct DCtrl *d, struct DCtrl_comp *comp)
{
    int ret = 0;
    struct SysCallResp sc;
    char name[64];
    int resp;

    memset(&sc, 0, sizeof(sc));
    name[0] = str_empty[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (d == 0)
        ret = 2;
    else if (comp == 0) {
        ret = 2;
        CDispatcher_SendError2Router(d->owner, msg_badComp);
    } else {
        resp = 0;
        if (StarRec_PAL_strlen(comp->name) + StarRec_PAL_strlen(str_close) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(d->owner, msg_nameTooLong);
        } else {
            StarRec_PAL_strcpy(name, comp->name);
            StarRec_PAL_strcat(name, str_close);
            ret = SysCallMgr_InitSysCallRespData(&sc, d->svc->router, name, 0, 0, &resp,
                                                 sDCtrl_VCardClose_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(d->owner, msg_initFailed);
            else {
                ret = SysCallMgr_Send(d->sysCallMgr, &sc, 60);
                switch (ret) {
                case 0:
                    if (resp != 1) {
                        ret = 1;
                        CDispatcher_SendError2Router(d->owner, msg_callFailed);
                    }
                    break;
                case 4:
                    CDispatcher_SendError2Router(d->owner, msg_timeout);
                    break;
                default:
                    ret = 1;
                    CDispatcher_SendError2Router(d->owner, msg_sendFailed);
                }
            }
        }
    }
    return ret;
}
