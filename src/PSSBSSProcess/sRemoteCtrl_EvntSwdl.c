/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-follow-jumps -fno-cse-skip-blocks */
struct RcFlags {
    void *owner;
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int swdl : 1;
};

struct GcfSrv {
    void *owner;
    char pad4[0xc0 - 4];
    struct RcFlags *grc;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int RcssSwDl_IsActive(void *p) __asm__("FUN_081003dc");
int sRemoteCtrl_EvntSwdl(void *handle, void *msg) __asm__("FUN_080ffc0c");

extern const char str_mode[] __asm__("s_082ed9e8");
extern const char msg_esInvalid[] __asm__("s_082ee850");
extern const char msg_esGetInteger[] __asm__("s_082ee878");

int sRemoteCtrl_EvntSwdl(void *handle, void *msg)
{
    int failed = 0;
    struct GcfSrv *c;
    int *mode = 0;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_esInvalid);
            failed = 1;
        } else if (GCFStruct_GetInteger(msg, str_mode, &mode) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_esGetInteger);
            failed = 1;
        } else {
            c->grc->swdl = *mode;
            if (c->grc->swdl == 0)
                RcssSwDl_IsActive(c->grc);
        }
    }
    return failed;
}
