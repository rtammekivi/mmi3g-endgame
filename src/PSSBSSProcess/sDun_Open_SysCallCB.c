/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DunChannel {
    char name[0x40];
    int handle;
    char peer[0x40];
    int peerHandle;
    int readId;
    int writeId;
    int writeDone;
    char *rxBuf;
    int rxLen;
};

struct Dun {
    void *owner;
    char pad4[0x54 - 4];
    struct DunChannel ch0;
    struct DunChannel ch1;
    int pad18c;
    int open;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int Dun_Common_SysCallResp(struct Dun *m, void *resp, const char *name, const char *value) __asm__("FUN_08166834");
int send_driver_rx_request(struct Dun *m, struct DunChannel *c) __asm__("FUN_08166c34");

extern const char str_systemError[] __asm__("s_08354928");
extern const char msg_noCall[] __asm__("s_08354940");
extern const char msg_badType[] __asm__("s_0835497c");
extern const char msg_respHeader[] __asm__("s_083549ac");
extern const char str_termHandle[] __asm__("s_083549f8");
extern const char msg_termHandle[] __asm__("s_08354a08");
extern const char str_termWrite[] __asm__("s_08354a5c");
extern const char msg_termWrite[] __asm__("s_08354a78");
extern const char str_termRead[] __asm__("s_08354ad4");
extern const char msg_termRead[] __asm__("s_08354aec");
extern const char str_paramError[] __asm__("s_0835449c");
extern const char msg_termWriteLen[] __asm__("s_08354b48");
extern const char msg_termReadLen[] __asm__("s_08354ba4");
extern const char str_gwHandle[] __asm__("s_08354bfc");
extern const char msg_gwHandle[] __asm__("s_08354c08");
extern const char str_gwWrite[] __asm__("s_08354c58");
extern const char msg_gwWrite[] __asm__("s_08354c6c");
extern const char str_gwRead[] __asm__("s_08354cc4");
extern const char msg_gwRead[] __asm__("s_08354cd8");
extern const char msg_gwWriteLen[] __asm__("s_08354d30");
extern const char msg_gwReadLen[] __asm__("s_08354d84");
extern const char str_ok[] __asm__("s_08354570");
extern const char str_result[] __asm__("s_08354580");
extern const char msg_resp[] __asm__("s_08354dd8");

int sDun_Open_SysCallCB(struct Dun *s, int *call) __asm__("FUN_08166d3c");

int sDun_Open_SysCallCB(struct Dun *s, int *call)
{
    struct Dun *m = s;
    int ret = 0;
    void *resp = 0;
    int *handle;
    const char *wname = 0;
    const char *rname = 0;
    const char *result;

    handle = 0;
    result = str_systemError;
    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respHeader);
    } else if (GCFStruct_GetInteger(call, str_termHandle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_termHandle);
    } else if (GCFStruct_GetString(call, str_termWrite, &wname) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_termWrite);
    } else if (GCFStruct_GetString(call, str_termRead, &rname) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_termRead);
    } else if (StarRec_PAL_strlen(wname) > 63) {
        ret = 1;
        result = str_paramError;
        CDispatcher_SendError2Router(m->owner, msg_termWriteLen);
    } else if (StarRec_PAL_strlen(rname) > 63) {
        ret = 1;
        result = str_paramError;
        CDispatcher_SendError2Router(m->owner, msg_termReadLen);
    } else {
        m->ch0.handle = *handle;
        m->ch1.peerHandle = *handle;
        StarRec_PAL_strcpy(m->ch1.peer, wname);
        m->ch1.writeDone = 1;
        StarRec_PAL_strcpy(m->ch0.name, rname);
    }
    if (ret != 1) {
        handle = 0;
        rname = 0;
        wname = 0;
        if (GCFStruct_GetInteger(call, str_gwHandle, &handle) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_gwHandle);
        } else if (GCFStruct_GetString(call, str_gwWrite, &wname) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_gwWrite);
        } else if (GCFStruct_GetString(call, str_gwRead, &rname) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_gwRead);
        } else if (StarRec_PAL_strlen(wname) > 63) {
            ret = 1;
            result = str_paramError;
            CDispatcher_SendError2Router(m->owner, msg_gwWriteLen);
        } else if (StarRec_PAL_strlen(rname) > 63) {
            ret = 1;
            result = str_paramError;
            CDispatcher_SendError2Router(m->owner, msg_gwReadLen);
        } else {
            m->ch0.peerHandle = *handle;
            m->ch1.handle = *handle;
            StarRec_PAL_strcpy(m->ch0.peer, wname);
            m->ch0.writeDone = 1;
            StarRec_PAL_strcpy(m->ch1.name, rname);
        }
    }
    if (ret != 1)
        result = str_ok;
    if (Dun_Common_SysCallResp(m, resp, str_result, result) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(m->owner, msg_resp);
    }
    if (ret != 1) {
        m->open = 1;
        send_driver_rx_request(m, &m->ch0);
        send_driver_rx_request(m, &m->ch1);
    }
    return ret;
}
