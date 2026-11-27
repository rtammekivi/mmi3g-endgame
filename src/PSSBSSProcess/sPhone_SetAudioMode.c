/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
    char pad04[0xee8 - 0x04];
    const char *audioMode;
    char padeec[0xf8c - 0xeec];
    unsigned int flags;
    void *eventMgr;
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_AudioEventComposeFunc(void *gcf, void *p) __asm__("FUN_0813c6a4");
int sPhone_SetHandsfreeMode(struct sPhone *p, int mode) __asm__("FUN_081290d0");
int sPhone_SetAudioMode(struct sPhone *p, const char *mode) __asm__("FUN_081291c4");

extern const char msg_saParam[] __asm__("s_083217e0");
extern const char ev_audio[] __asm__("s_08317754");
extern const char msg_saSend[] __asm__("s_0832180c");
extern const char msg_saHandsfree[] __asm__("s_0832183c");

int sPhone_SetAudioMode(struct sPhone *p, const char *mode)
{
    int err = 0;
    int r;

    if (p == 0)
        err = 1;
    else if (mode == 0) {
        CDispatcher_SendError2Router(p->owner, msg_saParam);
        err = 1;
    } else {
        if (StarRec_PAL_strcmp(mode, p->audioMode) != 0) {
            p->audioMode = mode;
            r = EventMgr_Send(p->eventMgr, ev_audio, p, sPhone_AudioEventComposeFunc);
            if (r != 0 && r != 3) {
                err = 1;
                CDispatcher_SendError2Router(p->owner, msg_saSend);
            }
        }
        if (sPhone_SetHandsfreeMode(p, (p->flags >> 20) & 1) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_saHandsfree);
            err = 1;
        }
    }
    return err;
}
