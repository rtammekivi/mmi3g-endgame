/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
    char pad04[0x18 - 0x04];
    const char *callName;
    char pad1c[0xc70 - 0x1c];
    void *callMgr;
    char padc74[0xeec - 0xc74];
    const char *dstAddr;
};

struct sPhoneWriteReq {
    int handle;
    const char *codec;
    const char *data;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_Write_callDataComposeFunc(void *gcf, struct sPhoneWriteReq *req) __asm__("FUN_08131504");
int sPhone_Write_respDataDecompFunc(void *gcf, const char **result) __asm__("FUN_08131578");
int sPhone_Write_Call(struct sPhone *p, int handle, const char *codec, const char *data) __asm__("FUN_081312e8");

extern const char res_default[] __asm__("s_08324ecc");
extern const char msg_wcInit[] __asm__("s_0832811c");
extern const char res_none[] __asm__("s_08326da8");
extern const char res_phoneOff[] __asm__("s_08328160");
extern const char msg_wcPhoneOff[] __asm__("s_08328178");
extern const char msg_wcResult[] __asm__("s_083281a4");
extern const char msg_wcTimeout[] __asm__("s_083281e8");

int sPhone_Write_Call(struct sPhone *p, int handle, const char *codec, const char *data)
{
    int ret = 1;
    struct sPhoneWriteReq req;
    struct SysCallResp sc;
    const char *result;

    memset(&sc, 0, sizeof(sc));
    if (p != 0) {
        result = res_default;
        req.handle = handle;
        req.codec = codec;
        req.data = data;
        if (SysCallMgr_InitSysCallRespData(&sc, p->dstAddr, p->callName, &req,
                                           sPhone_Write_callDataComposeFunc, &result,
                                           sPhone_Write_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(p->owner, msg_wcInit);
        else {
            ret = SysCallMgr_Send(p->callMgr, &sc, 3);
            if (ret == 0) {
                if (StarRec_PAL_strcmp(result, res_none) != 0) {
                    if (StarRec_PAL_strcmp(result, res_phoneOff) == 0)
                        CDispatcher_SendInfo2Router(p->owner, msg_wcPhoneOff);
                    else {
                        CDispatcher_SendError2Router(p->owner, msg_wcResult);
                        ret = 1;
                    }
                }
            } else
                CDispatcher_SendError2Router(p->owner, msg_wcTimeout);
        }
    }
    return ret;
}
