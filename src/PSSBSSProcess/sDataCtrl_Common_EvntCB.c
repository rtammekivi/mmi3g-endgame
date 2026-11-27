/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataCtrl {
    void *owner;
};

struct DataCtrl_evnt {
    int type;
    char pad4[16];
    const char *name;
};

struct DataCtrl_evntHandler {
    const char *name;
    int (*fn)(struct DataCtrl *m, struct DataCtrl_evnt *ev);
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

extern struct DataCtrl_evntHandler DataCtrl_evntHandlers[] __asm__("s_08262bb8");

extern const char msg_noEvnt[] __asm__("s_08261c54");
extern const char msg_badType[] __asm__("s_08261c94");
extern const char msg_noFn[] __asm__("s_08261cc8");
extern const char msg_unhandled[] __asm__("s_08261d00");

int sDataCtrl_Common_EvntCB(struct DataCtrl *m, struct DataCtrl_evnt *ev) __asm__("FUN_08060fb4");

int sDataCtrl_Common_EvntCB(struct DataCtrl *m, struct DataCtrl_evnt *ev)
{
    int ret = 0;
    int handled = 0;
    struct DataCtrl_evntHandler *h;
    char buf[128];

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (ev->type != 4) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else {
        h = DataCtrl_evntHandlers;
        while (h->name != 0) {
            if (StarRec_PAL_strcmp(h->name, ev->name) == 0) {
                handled = 1;
                if (h->fn == 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_noFn);
                } else
                    ret = h->fn(m, ev);
            } else
                h++;
            if (handled)
                break;
        }
        if (!handled) {
            StarRec_PAL_sprintf(buf, msg_unhandled, ev->name);
            ret = 1;
            CDispatcher_SendError2Router(m->owner, buf);
        }
    }
    return ret;
}

