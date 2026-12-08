/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Modem {
    void *owner;
    char pad4[0x54 - 4];
    char readName[64];
    char writeName[64];
    void *resp;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int Modem_TypeFromString(const char *s, int *value) __asm__("FUN_081665ec");
int Modem_DataModeFromString(const char *s, int *value) __asm__("FUN_08166608");
int Modem_LineFromString(const char *s, int *value) __asm__("FUN_08166624");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int sModem_ChatStart(struct Modem *m, char *script) __asm__("FUN_08165de4");
int Modem_Common_SysCallResp(struct Modem *m, void *resp, const char *name, const char *value) __asm__("FUN_081650b8");

extern const char *modem_dialFmt __asm__("d_083b2668");

extern const char str_systemError[] __asm__("s_08352f00");
extern const char msg_noCall[] __asm__("s_083539a4");
extern const char msg_badType[] __asm__("s_083539e4");
extern const char msg_respFailed[] __asm__("s_083538cc");
extern const char str_void[] __asm__("s_08352fdc");
extern const char str_writeCallName[] __asm__("s_08352fe4");
extern const char str_readCallName[] __asm__("s_08352ff4");
extern const char msg_appendString[] __asm__("s_08353a18");
extern const char str_handle[] __asm__("s_08353050");
extern const char msg_appendInt[] __asm__("s_08353a64");
extern const char str_number[] __asm__("s_08353aac");
extern const char str_parameterError[] __asm__("s_0835311c");
extern const char msg_number[] __asm__("s_08353ab4");
extern const char str_type[] __asm__("s_08353b04");
extern const char msg_type[] __asm__("s_08353b0c");
extern const char str_datamode[] __asm__("s_08353b5c");
extern const char msg_datamode[] __asm__("s_08353b68");
extern const char str_line[] __asm__("s_08353bbc");
extern const char msg_line[] __asm__("s_08353bc4");
extern const char str_notAllowed[] __asm__("s_0835391c");
extern const char msg_notOpened[] __asm__("s_08353c14");
extern const char msg_busy[] __asm__("s_08353c44");
extern const char str_result[] __asm__("s_083530c8");
extern const char msg_sendFailed[] __asm__("s_083537f8");

int sModem_OpenDC_SysCallCB(struct Modem *m, int *call) __asm__("FUN_08165fb8");

int sModem_OpenDC_SysCallCB(struct Modem *m, int *call)
{
    register struct Modem *p __asm__("r10") = m;
    int ret = 0;
    int open = 0;
    const char *result = str_systemError;
    void *resp = 0;
    const char *number = 0;
    const char *typeStr = 0;
    int type;
    const char *modeStr = 0;
    int datamode;
    const char *lineStr = 0;
    int line;
    int dial;
    int mode;
    int fail;
    int ln;
    register const char *fmt __asm__("r13");
    const char *num;
    char *buf;
    unsigned int len;

    if (m->readName[0] != 0 && m->writeName[0] != 0)
        open = 1;
    if (p == 0)
        ;
    else if (call == 0)
        CDispatcher_SendError2Router(p->owner, msg_noCall);
    else if (*call != 1)
        CDispatcher_SendError2Router(p->owner, msg_badType);
    else if (GCFStruct_CreateRespHeader(call, &resp) != 0)
        CDispatcher_SendError2Router(p->owner, msg_respFailed);
    else if (GCFStruct_AppendStringFV(resp, str_writeCallName, open ? p->writeName : str_void) != 0
             || GCFStruct_AppendStringFV(resp, str_readCallName, open ? p->readName : str_void) != 0)
        CDispatcher_SendError2Router(p->owner, msg_appendString);
    else if (GCFStruct_AppendIntFV(resp, str_handle, open ? p->handle : -1) != 0)
        CDispatcher_SendError2Router(p->owner, msg_appendInt);
    else {
        if (GCFStruct_GetString(call, str_number, &number) != 0) {
            result = str_parameterError;
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_number);
        } else if (GCFStruct_GetIdentifier(call, str_type, &typeStr) != 0 || Modem_TypeFromString(typeStr, &type) != 0) {
            result = str_parameterError;
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_type);
        } else if (GCFStruct_GetIdentifier(call, str_datamode, &modeStr) != 0 || Modem_DataModeFromString(modeStr, &datamode) != 0) {
            result = str_parameterError;
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_datamode);
        } else if (GCFStruct_GetIdentifier(call, str_line, &lineStr) != 0 || Modem_LineFromString(lineStr, &line) != 0) {
            result = str_parameterError;
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_line);
        } else if (p->writeName[0] == 0 || p->readName[0] == 0) {
            result = str_notAllowed;
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_notOpened);
        } else if (p->resp != 0) {
            result = str_notAllowed;
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_busy);
        }
        if (ret == 1) {
            if (Modem_Common_SysCallResp(p, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(p->owner, msg_sendFailed);
            }
        } else {
            num = number;
            p->resp = resp;
            fmt = modem_dialFmt;
            dial = 71;
            if (type == 0)
                dial = 12;
            mode = 0;
            if (datamode == 1)
                mode = 1;
            ln = 1;
            if (line == 0)
                ln = 0;
            fail = 0;
            len = StarRec_PAL_strlen(fmt);
            len += StarRec_PAL_strlen(num);
            buf = internStarRec_PAL_malloc(len + 20);
            if (buf == 0)
                goto err;
            if (StarRec_PAL_sprintf(buf, fmt, dial, mode, ln, num) < 0 || sModem_ChatStart(p, buf) != 0) {
                internStarRec_PAL_free(buf);
            err:
                fail = 1;
            }
            if (fail) {
                if (Modem_Common_SysCallResp(p, resp, str_result, str_systemError) != 0) {
                    GCFStruct_FreeGCFStruct(resp);
                    CDispatcher_SendError2Router(p->owner, msg_sendFailed);
                }
                p->resp = 0;
            }
        }
    }
    return 0;
}
