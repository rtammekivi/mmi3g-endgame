/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcResult {
    int code;
    const char *name;
};

struct GcfSrv {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *msg, const char *name, const char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GRemoteCtrl_PostMsg(struct GcfSrv *c, int id, const void *data, int len) __asm__("FUN_0810e414");
int sRemoteCtrl_RespSwitchAudio(void *handle, void *msg) __asm__("FUN_080fed34");

extern const char str_result[] __asm__("s_082ecca4");
extern const char str_rcCtrlOk[] __asm__("s_082eb31c");
extern const char str_rcCtrlAborted[] __asm__("s_082eb328");
extern const char str_rcCtrlParameterError[] __asm__("s_082eb338");
extern const char str_rcCtrlError[] __asm__("s_082eb350");
extern const char str_rcCtrlTimeout[] __asm__("s_082eb360");
extern const char msg_rsaInvalid[] __asm__("s_082eda60");
extern const char msg_rsaGetIdentifier[] __asm__("s_082eda90");
extern const char msg_rsaPost[] __asm__("s_082edad8");

static const struct RcResult rcResults[] = {
    { 0xffff, str_rcCtrlOk },
    { 0x1f5, str_rcCtrlAborted },
    { 0x15, str_rcCtrlParameterError },
    { 0, str_rcCtrlError },
    { 0, str_rcCtrlTimeout },
    { 0, 0 },
};

int sRemoteCtrl_RespSwitchAudio(void *handle, void *msg)
{
    int failed = 0;
    struct GcfSrv *c;
    const char *result = 0;
    const struct RcResult *r;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_rsaInvalid);
            failed = 1;
        } else if (GCFStruct_GetIdentifier(msg, str_result, &result) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_rsaGetIdentifier);
            failed = 1;
        } else {
            for (r = rcResults; r->name != 0; r++)
                if (StarRec_PAL_strcmp(r->name, result) == 0)
                    break;
            if (GRemoteCtrl_PostMsg(c, 3, r, 0) == 0) {
                if (c != 0)
                    CDispatcher_SendError2Router(c->owner, msg_rsaPost);
                failed = 1;
            }
        }
    }
    return failed;
}
