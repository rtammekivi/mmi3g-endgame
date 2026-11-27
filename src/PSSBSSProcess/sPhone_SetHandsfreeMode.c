/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneCall {
    int state;
    char pad04[0x16c - 0x04];
};

struct sPhone {
    void *owner;
    char pad04[0xec - 0x04];
    struct sPhoneCall call[8];
    char padc4c[0xc4c - 0xec - 8 * 0x16c];
    int curCall;
    char padc50[0xee4 - 0xc50];
    const char *handsfreeMode;
    const char *audioMode;
    char padeec[0xf88 - 0xeec];
    int f88;
    char padf8c[0xf90 - 0xf8c];
    void *eventMgr;
    char padf94[0xfa0 - 0xf94];
    int fa0;
    int fa4;
    int fa8;
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_HandsfreeEventComposeFunc(void *gcf, void *p) __asm__("FUN_08137c68");
int sPhone_SetHandsfreeMode(struct sPhone *p, int mode) __asm__("FUN_081290d0");

extern const char hf_off[] __asm__("s_0831799c");
extern const char audio_on[] __asm__("s_08321788");
extern const char hf_on[] __asm__("s_08321798");
extern const char ev_handsfree[] __asm__("s_08317764");
extern const char msg_shSend[] __asm__("s_083217ac");

int sPhone_SetHandsfreeMode(struct sPhone *p, int mode)
{
    int err = 0;
    const char *hf;
    int r;

    if (p == 0)
        err = 1;
    hf = hf_off;
    if (p->fa4 == 1) {
        if (p->fa8 == 0 && (mode == 1 || p->fa0 == 1))
            hf = hf_on;
    } else if (StarRec_PAL_strcmp(p->audioMode, audio_on) == 0 && (mode == 1 || p->fa0 == 1)
               && (p->call[p->curCall].state != 4 || p->f88 != 0))
        hf = hf_on;
    if (StarRec_PAL_strcmp(p->handsfreeMode, hf) != 0) {
        p->handsfreeMode = hf;
        r = EventMgr_Send(p->eventMgr, ev_handsfree, p, sPhone_HandsfreeEventComposeFunc);
        if (r != 0 && r != 3) {
            err = 1;
            CDispatcher_SendError2Router(p->owner, msg_shSend);
        }
    }
    return err;
}
