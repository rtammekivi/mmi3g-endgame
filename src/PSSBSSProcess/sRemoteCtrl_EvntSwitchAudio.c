/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-follow-jumps -fno-cse-skip-blocks */
struct GcfSrv {
    void *owner;
    char pad4[0xc0 - 4];
    void *grc;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *msg, const char *name, int **value) __asm__("FUN_08048fc0");
void GRemoteCtrl_AudioSwitched(void *grc, int mode) __asm__("FUN_0810776c");
int sRemoteCtrl_EvntSwitchAudio(void *handle, void *msg) __asm__("FUN_080feddc");

extern const char str_mode[] __asm__("s_082ed9e8");
extern const char msg_esaInvalid[] __asm__("s_082edb18");
extern const char msg_esaGetInteger[] __asm__("s_082edb48");

int sRemoteCtrl_EvntSwitchAudio(void *handle, void *msg)
{
    int failed = 0;
    struct GcfSrv *c;
    int *mode = 0;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_esaInvalid);
            failed = 1;
        } else if (GCFStruct_GetInteger(msg, str_mode, &mode) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_esaGetInteger);
            failed = 1;
        } else {
            GRemoteCtrl_AudioSwitched(c->grc, *mode);
        }
    }
    return failed;
}
