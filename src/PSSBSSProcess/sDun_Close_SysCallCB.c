/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DunChannel {
    char data[0x9c];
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
int Dun_Common_SysCallResp(struct Dun *m, void *resp, const char *name, const char *value) __asm__("FUN_08166834");
void sDun_ClearChannel(struct DunChannel *c) __asm__("FUN_081667f8");

extern const char str_paramError[] __asm__("s_0835449c");
extern const char msg_noCall[] __asm__("s_083544b8");
extern const char msg_badType[] __asm__("s_083544f4");
extern const char msg_respHeader[] __asm__("s_08354524");
extern const char str_ok[] __asm__("s_08354570");
extern const char str_result[] __asm__("s_08354580");
extern const char msg_resp[] __asm__("s_08354588");

int sDun_Close_SysCallCB(struct Dun *s, int *call) __asm__("FUN_081668d0");

int sDun_Close_SysCallCB(struct Dun *s, int *call)
{
    struct Dun *m = s;
    int ret = 0;
    void *resp = 0;
    const char *result = str_paramError;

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
    }
    if (ret != 1)
        result = str_ok;
    if (Dun_Common_SysCallResp(m, resp, str_result, result) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(m->owner, msg_resp);
    }
    m->open = 0;
    sDun_ClearChannel(&m->ch1);
    sDun_ClearChannel(&m->ch0);
    return ret;
}
