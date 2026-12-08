/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-if-conversion */
struct NetAccess {
    void *owner;
    char pad4[0x180 - 4];
    unsigned int status;
    int pad184;
    int state;
    int powerState;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
const char *sNetAccess_NADStatusToString(const unsigned int *state) __asm__("FUN_0814bc68") __attribute__((pure));
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char msg_invalidMsg[] __asm__("s_0834a03c");
extern const char msg_badType[] __asm__("s_0834a06c");
extern const char msg_respFailed[] __asm__("s_0834a0a0");
extern const char msg_sendFailed[] __asm__("s_0834a0e4");
extern const char str_undefined[] __asm__("s_08347830");
extern const char str_status[] __asm__("s_08349a2c");

int sNetAccess_GetStatCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814e734");

int sNetAccess_GetStatCallback(void *h, struct NetAccess_Call *call)
{
    int err = 0;
    void *resp = 0;
    struct NetAccess *n;
    const char *str;

    if (h == 0)
        err = 1;
    else {
        n = h;
        if (call == 0) {
            CDispatcher_SendError2Router(n->owner, msg_invalidMsg);
            err = 1;
        } else if (call->type != 1) {
            CDispatcher_SendError2Router(n->owner, msg_badType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_respFailed);
                err = 1;
            }
            if (err == 0) {
                if (n->powerState != 0)
                    str = sNetAccess_NADStatusToString(&n->status);
                else {
                    switch (n->status) {
                    case 0:
                        str = str_undefined;
                        break;
                    case 1:
                        str = sNetAccess_NADStatusToString(&n->status);
                        break;
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                        str = str_undefined;
                        break;
                    case 7:
                        str = sNetAccess_NADStatusToString(&n->status);
                        break;
                    default:
                        str = str_undefined;
                    }
                }
                if (sNetAccess_SendGCFResp(n, resp, str_status, str) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                    err = 1;
                }
            }
            if (err != 0 && resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
