/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Modem {
    void *owner;
    char pad4[0x54 - 4];
    char readName[0x94 - 0x54];
    char writeName[0xd8 - 0x94];
    int handle;
    int maxRead;
    int maxWrite;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int Modem_Common_SysCallResp(struct Modem *m, void *resp, const char *name, const char *value) __asm__("FUN_081650b8");

extern const char str_systemError[] __asm__("s_08352f00");
extern const char msg_noCall[] __asm__("s_08352f1c");
extern const char msg_badType[] __asm__("s_08352f5c");
extern const char msg_respFailed[] __asm__("s_08352f8c");
extern const char str_void[] __asm__("s_08352fdc");
extern const char str_writeCallName[] __asm__("s_08352fe4");
extern const char str_readCallName[] __asm__("s_08352ff4");
extern const char msg_appendString[] __asm__("s_08353004");
extern const char str_handle[] __asm__("s_08353050");
extern const char str_maxRead[] __asm__("s_08353058");
extern const char str_maxWrite[] __asm__("s_08353064");
extern const char msg_appendInt[] __asm__("s_08353070");
extern const char str_ok[] __asm__("s_083530b8");
extern const char str_result[] __asm__("s_083530c8");
extern const char msg_sendFailed[] __asm__("s_083530d0");

int sModem_Start_SysCallCB(struct Modem *m, int *call) __asm__("FUN_08165154");

int sModem_Start_SysCallCB(struct Modem *m, int *call)
{
    struct Modem *p = m;
    int ret = 0;
    int open = 0;
    void *resp = 0;
    const char *result = str_systemError;

    if (m->readName[0] != 0 && m->writeName[0] != 0)
        open = 1;
    if (p == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_noCall);
    } else if (*call != 1) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_respFailed);
    } else if (GCFStruct_AppendStringFV(resp, str_writeCallName, open ? p->writeName : str_void) != 0
               || GCFStruct_AppendStringFV(resp, str_readCallName, open ? p->readName : str_void) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_appendString);
    } else if (GCFStruct_AppendIntFV(resp, str_handle, open ? p->handle : -1) != 0
               || GCFStruct_AppendIntFV(resp, str_maxRead, open ? p->maxRead : -1) != 0
               || GCFStruct_AppendIntFV(resp, str_maxWrite, open ? p->maxWrite : -1) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_appendInt);
    }
    if (ret != 1)
        result = str_ok;
    if (Modem_Common_SysCallResp(p, resp, str_result, result) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(p->owner, msg_sendFailed);
    }
    return 0;
}
