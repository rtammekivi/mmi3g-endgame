/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GRemote {
    char pad0[0x94a0];
    int readHandle;
};

struct GcfSrv {
    void *owner;
    char pad4[0x24 - 4];
    const char *name;
    char *writeCallName;
    char *readCallName;
    char pad30[0x34 - 0x30];
    int readHandle;
    void *server;
    char pad3c[0xac - 0x3c];
    int handle;
    int state;
    char padB4[0xc0 - 0xb4];
    struct GRemote *grc;
};

struct RcMsg {
    int type;
};

struct GRemoteOpen {
    int ctx;
    int (*write)(struct GcfSrv *c, const void *data, unsigned int len);
    int (*read)(void *handle, void *buf, int size);
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *msg, const char *name, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemote_Open(struct GRemote *grc, struct GRemoteOpen *p) __asm__("FUN_0810722c");
int sRemoteCtrl_ReadFunc(void *handle, void *buf, int size) __asm__("FUN_080fdf20");
int RemoteCtrl_WriteFunc(struct GcfSrv *s, const void *data, unsigned int len) __asm__("FUN_080ff52c");
int sRemoteCtrl_SendReadCall(struct GcfSrv *c) __asm__("FUN_080fe5c8");
int RemoteCtrl_SendGCFResp(struct GcfSrv *c, void *gcf, const char *ident, const char *value) __asm__("FUN_080fd4f0");
int sRemoteCtrl_CallOpen(void *handle, struct RcMsg *msg) __asm__("FUN_080fe6f0");

extern const char str_resultOk[] __asm__("s_082ecaf8");
extern const char str_resultNotOpen[] __asm__("s_082ecbdc");
extern const char str_resultParameterError[] __asm__("s_082ed2a0");
extern const char str_resultNotAllowed[] __asm__("s_082ed384");
extern const char str_result[] __asm__("s_082ecca4");
extern const char str_handle[] __asm__("s_082ed0dc");
extern const char str_writeCallName[] __asm__("s_082ed24c");
extern const char str_readCallName[] __asm__("s_082ed2c4");
extern const char msg_coInvalid[] __asm__("s_082ed1b4");
extern const char msg_coType[] __asm__("s_082ed1e0");
extern const char msg_coRespHeader[] __asm__("s_082ed210");
extern const char msg_coWriteName[] __asm__("s_082ed25c");
extern const char msg_coReadName[] __asm__("s_082ed2d4");
extern const char msg_coHandle[] __asm__("s_082ed318");
extern const char msg_coAlreadyOpen[] __asm__("s_082ed354");
extern const char msg_coNoServer[] __asm__("s_082ed3a4");
extern const char msg_coCallocWrite[] __asm__("s_082ed3d8");
extern const char msg_coCallocRead[] __asm__("s_082ed41c");
extern const char msg_coStrcpyWrite[] __asm__("s_082ed45c");
extern const char msg_coStrcpyRead[] __asm__("s_082ed4a0");
extern const char msg_coOpen[] __asm__("s_082ed4e0");
extern const char msg_coSendReadCall[] __asm__("s_082ed510");
extern const char msg_coSendResp[] __asm__("s_082ed54c");
extern const char msg_coFinished[] __asm__("s_082ed588");

int sRemoteCtrl_CallOpen(void *handle, struct RcMsg *msg)
{
    int failed = 0;
    struct GcfSrv *c = 0;
    struct GRemoteOpen p;
    char buf[200];
    const char *writeName = 0;
    const char *result = str_resultOk;
    const char *readName = 0;
    void *resp = 0;
    int *h = 0;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_coInvalid);
            failed = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(c->owner, msg_coType);
            failed = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(c->owner, msg_coRespHeader);
                failed = 1;
            } else if (GCFStruct_GetString(msg, str_writeCallName, &writeName) != 0) {
                CDispatcher_SendWarning2Router(c->owner, msg_coWriteName);
                result = str_resultParameterError;
            } else if (GCFStruct_GetString(msg, str_readCallName, &readName) != 0) {
                CDispatcher_SendWarning2Router(c->owner, msg_coReadName);
                result = str_resultParameterError;
            } else if (GCFStruct_GetInteger(msg, str_handle, &h) != 0) {
                CDispatcher_SendWarning2Router(c->owner, msg_coHandle);
                result = str_resultParameterError;
            } else if (c->state != 2) {
                CDispatcher_SendWarning2Router(c->owner, msg_coAlreadyOpen);
                result = str_resultNotAllowed;
            } else if (c->server == 0) {
                CDispatcher_SendWarning2Router(c->owner, msg_coNoServer);
                result = str_resultNotOpen;
            } else {
                c->writeCallName = internStarRec_PAL_calloc(StarRec_PAL_strlen(writeName) + 1, 1);
                if (c->writeCallName == 0) {
                    CDispatcher_SendError2Router(c->owner, msg_coCallocWrite);
                    failed = 1;
                } else {
                    c->readCallName = internStarRec_PAL_calloc(StarRec_PAL_strlen(readName) + 1, 1);
                    if (c->readCallName == 0) {
                        if (c != 0)
                            CDispatcher_SendError2Router(c->owner, msg_coCallocRead);
                        failed = 1;
                    } else if (StarRec_PAL_strcpy(c->writeCallName, writeName) == 0) {
                        if (c != 0)
                            CDispatcher_SendError2Router(c->owner, msg_coStrcpyWrite);
                        failed = 1;
                    } else if (StarRec_PAL_strcpy(c->readCallName, readName) == 0) {
                        if (c != 0)
                            CDispatcher_SendError2Router(c->owner, msg_coStrcpyRead);
                        failed = 1;
                    } else {
                        c->handle = *h;
                        p.ctx = (int)c;
                        p.read = sRemoteCtrl_ReadFunc;
                        p.write = RemoteCtrl_WriteFunc;
                        if (GRemote_Open(c->grc, &p) != 0) {
                            if (c != 0)
                                CDispatcher_SendError2Router(c->owner, msg_coOpen);
                            failed = 1;
                        } else {
                            c->state = 0;
                            c->grc->readHandle = c->readHandle;
                            if (sRemoteCtrl_SendReadCall(c) != 0) {
                                if (c != 0)
                                    CDispatcher_SendError2Router(c->owner, msg_coSendReadCall);
                                failed = 1;
                            }
                        }
                    }
                }
            }
            if (failed == 0) {
                if (RemoteCtrl_SendGCFResp(c, resp, str_result, result) != 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_coSendResp);
                    failed = 1;
                    GCFStruct_FreeGCFStruct(resp);
                }
            } else {
                if (c->writeCallName != 0) {
                    internStarRec_PAL_free(c->writeCallName);
                    c->writeCallName = 0;
                }
                if (c->readCallName != 0) {
                    internStarRec_PAL_free(c->readCallName);
                    c->readCallName = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    StarRec_PAL_sprintf(buf, msg_coFinished, c->name);
    if (c != 0)
        CDispatcher_SendWarning2Router(c->owner, buf);
    return failed;
}
