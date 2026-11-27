/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcMode {
    int code;
    const char *name;
};

struct GcfSrv {
    void *owner;
    char pad4[0xc0 - 4];
    void *grc;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetString(void *msg, const char *name, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void GRemoteCtrl_ModeChanged(void *grc, int mode) __asm__("FUN_081076fc");
int sRemoteCtrl_EvntModeChanged(void *handle, void *msg) __asm__("FUN_080fee50");

extern const char str_mode[] __asm__("s_082ed9e8");
extern const struct RcMode rcModes[] __asm__("d_082eed98");
extern const char msg_emcInvalid[] __asm__("s_082edba0");
extern const char msg_emcGetString[] __asm__("s_082edbd0");

int sRemoteCtrl_EvntModeChanged(void *handle, void *msg)
{
    int failed = 0;
    struct GcfSrv *c;
    const char *mode = 0;
    const struct RcMode *m;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_emcInvalid);
            failed = 1;
        } else if (GCFStruct_GetString(msg, str_mode, &mode) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_emcGetString);
            failed = 1;
        } else {
            for (m = rcModes; m->name != 0; m++)
                if (StarRec_PAL_strcmp(m->name, mode) == 0)
                    break;
            GRemoteCtrl_ModeChanged(c->grc, m->code);
        }
    }
    return failed;
}
