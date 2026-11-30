/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x34 - 0x0c];
    char prefix[0x5b0 - 0x34];
    char router[1];
};

struct DDResp {
    void *owner;
    char *value;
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
int sDD_PhoneReadSIMID_respDataDecompFunc(void *gcf, struct DDResp *resp) __asm__("FUN_08087b28");

extern const char d_08290d14[] __asm__("d_08290d14");
extern const char msg_badValue[] __asm__("s_0829571c");
extern const char str_sysCall[] __asm__("s_08295758");
extern const char msg_tooLong[] __asm__("s_08295764");
extern const char msg_initFailed[] __asm__("s_082957b4");
extern const char msg_timeout[] __asm__("s_08295808");
extern const char msg_sendFailed[] __asm__("s_08295838");

int DD_PhoneReadSIMID_Call(struct DD *m, char *value) __asm__("FUN_080879e4");

int DD_PhoneReadSIMID_Call(struct DD *m, char *value)
{
    struct DDResp resp;
    struct SysCallResp sc;
    char name[64];
    int ret = 0;

    memset(&sc, 0, sizeof(sc));
    name[0] = d_08290d14[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (value == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badValue);
    } else {
        resp.value = value;
        resp.result = 0;
        resp.owner = m->owner;
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, 0, 0, &resp,
                                               sDD_PhoneReadSIMID_respDataDecompFunc) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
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
    }
    return ret;
}
