/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess {
    void *owner;
    char pad4[0x18c - 4];
    unsigned int powerState;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_undefined[] __asm__("s_083478e0");
extern const char str_check[] __asm__("s_083478ec");
extern const char str_off[] __asm__("d_083478f2+2");
extern const char str_on[] __asm__("d_08347905+3");
extern const char msg_invalidMsg[] __asm__("s_08348964");
extern const char msg_badType[] __asm__("s_08348994");
extern const char msg_respFailed[] __asm__("s_083489cc");
extern const char str_powerState[] __asm__("s_08348a10");
extern const char msg_sendFailed[] __asm__("s_08348a1c");

int sNetAccess_GetPowerCallback(struct NetAccess *n, struct NetAccess_Call *call) __asm__("FUN_0814d374");

int sNetAccess_GetPowerCallback(struct NetAccess *n, struct NetAccess_Call *call)
{
    char state[12];
    void *resp;
    int err = 0;

    memcpy(state, str_undefined, 10);
    resp = 0;
    if (n == 0)
        err = 1;
    else if (call == 0) {
        CDispatcher_SendError2Router(n->owner, msg_invalidMsg);
        err = 1;
    } else if (call->type != 1) {
        CDispatcher_SendError2Router(n->owner, msg_badType);
        err = 1;
    } else {
        if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_respFailed);
            err = 1;
        } else {
            switch (n->powerState) {
            case 0:
                StarRec_PAL_strcpy(state, str_undefined);
                break;
            case 1:
                StarRec_PAL_strcpy(state, str_check);
                break;
            case 2:
            case 3:
            case 5:
            case 6:
                StarRec_PAL_strcpy(state, str_off);
                break;
            case 4:
                StarRec_PAL_strcpy(state, str_on);
                break;
            default:
                StarRec_PAL_strcpy(state, str_undefined);
                break;
            }
            if (sNetAccess_SendGCFResp(n, resp, str_powerState, state) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                err = 1;
            }
        }
        if (err != 0 && resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return err;
}
