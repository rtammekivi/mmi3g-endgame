/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Modem {
    void *owner;
    char pad4[0x54 - 4];
    char readName[64];
    char writeName[64];
    void *resp;
    int handle;
    int maxRead;
    int maxWrite;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int Modem_Common_SysCallResp(struct Modem *m, void *resp, const char *name, const char *value) __asm__("FUN_081650b8");

extern const char str_systemError[] __asm__("s_08352f00");
extern const char msg_noCall[] __asm__("s_08353244");
extern const char msg_badType[] __asm__("s_08353284");
extern const char msg_respFailed[] __asm__("s_083532b4");
extern const char str_handle[] __asm__("s_08353050");
extern const char msg_handle[] __asm__("s_08353300");
extern const char str_writeCallName[] __asm__("s_08352fe4");
extern const char msg_writeCallName[] __asm__("s_08353350");
extern const char str_readCallName[] __asm__("s_08352ff4");
extern const char msg_readCallName[] __asm__("s_083533a8");
extern const char str_maxRead[] __asm__("s_08353058");
extern const char msg_maxRead[] __asm__("s_083533fc");
extern const char str_maxWrite[] __asm__("s_08353064");
extern const char msg_maxWrite[] __asm__("s_0835344c");
extern const char str_parameterError[] __asm__("s_0835311c");
extern const char msg_writeTooLong[] __asm__("s_0835349c");
extern const char msg_readTooLong[] __asm__("s_083534f0");
extern const char str_ok[] __asm__("s_083530b8");
extern const char str_result[] __asm__("s_083530c8");
extern const char msg_sendFailed[] __asm__("s_08353544");

int sModem_Open_SysCallCB(struct Modem *m, int *call) __asm__("FUN_081653a0");

int sModem_Open_SysCallCB(struct Modem *m, int *call)
{
    int ret = 0;
    const char *result = str_systemError;
    void *resp = 0;
    const char *writeName = 0;
    const char *readName = 0;
    int *handle = 0;
    int *maxRead = 0;
    int *maxWrite = 0;

    if (m == 0)
        ;
    else if (call == 0)
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    else if (*call != 1)
        CDispatcher_SendError2Router(m->owner, msg_badType);
    else if (GCFStruct_CreateRespHeader(call, &resp) != 0)
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    else {
        if (GCFStruct_GetInteger(call, str_handle, &handle) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_handle);
        } else if (GCFStruct_GetString(call, str_writeCallName, &writeName) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_writeCallName);
        } else if (GCFStruct_GetString(call, str_readCallName, &readName) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_readCallName);
        } else if (GCFStruct_GetInteger(call, str_maxRead, &maxRead) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_maxRead);
        } else if (GCFStruct_GetInteger(call, str_maxWrite, &maxWrite) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_maxWrite);
        } else if (StarRec_PAL_strlen(writeName) > 63) {
            ret = 1;
            result = str_parameterError;
            CDispatcher_SendError2Router(m->owner, msg_writeTooLong);
        } else if (StarRec_PAL_strlen(readName) > 63) {
            result = str_parameterError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_readTooLong);
        } else {
            m->handle = *handle;
            m->maxRead = *maxRead;
            m->maxWrite = *maxWrite;
            StarRec_PAL_strcpy(m->writeName, writeName);
            StarRec_PAL_strcpy(m->readName, readName);
        }
        if (ret != 1)
            result = str_ok;
        if (Modem_Common_SysCallResp(m, resp, str_result, result) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return 0;
}
