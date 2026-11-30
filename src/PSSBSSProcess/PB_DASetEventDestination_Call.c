/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[0x60 - 0x20];
    char prefix[1];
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
int sPB_DASetEventDestination_callDataComposeFunc(void *gcf, const char **req) __asm__("FUN_0805a320");
int sPB_DASetEventDestination_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_0805a35c");

extern const char d_0825213b[] __asm__("d_0825213b");
extern const char str_sysCall[] __asm__("s_0825402c");
extern const char msg_tooLong[] __asm__("s_08253f20");
extern const char msg_initFailed[] __asm__("s_08254044");
extern const char msg_timeout[] __asm__("s_0825409c");
extern const char msg_sendFailed[] __asm__("s_082540d4");

int PB_DASetEventDestination_Call(struct PB *m) __asm__("FUN_0805a200");

int PB_DASetEventDestination_Call(struct PB *m)
{
    struct SysCallResp sc = {0};
    char name[64];
    int resp;
    const char *req;
    int ret = 0;

    name[0] = d_0825213b[1];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 1;
    else {
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            resp = 0;
            req = m->router;
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sPB_DASetEventDestination_callDataComposeFunc, &resp,
                                               sPB_DASetEventDestination_respDataDecompFunc) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
                case 0:
                    if (resp != 1)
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
    }
    return ret;
}
