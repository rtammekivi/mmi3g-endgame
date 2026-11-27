/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
};

struct VCardDyn_evnt {
    int type;
    char pad4[16];
    const char *name;
};

struct VCardDyn_evntHandler {
    const char *name;
    int (*fn)(struct VCardDyn *m, struct VCardDyn_evnt *ev);
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

extern struct VCardDyn_evntHandler VCardDyn_evntHandlers[] __asm__("d_082bfc38");

extern const char msg_noEvnt[] __asm__("s_082bd658");
extern const char msg_badType[] __asm__("s_082bd698");
extern const char msg_noFn[] __asm__("s_082bd6cc");
extern const char msg_ignored[] __asm__("s_082bd704");

int sVCardDyn_Common_EvntCB(struct VCardDyn *m, struct VCardDyn_evnt *ev) __asm__("FUN_080a1068");

int sVCardDyn_Common_EvntCB(struct VCardDyn *m, struct VCardDyn_evnt *ev)
{
    int handled = 0;
    int ret = 0;
    struct VCardDyn_evntHandler *h;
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
        h = VCardDyn_evntHandlers;
        while (h->name != 0) {
            if (StarRec_PAL_strcmp(h->name, ev->name) == 0) {
                handled = 1;
                if (h->fn == 0) {
                    CDispatcher_SendError2Router(m->owner, msg_noFn);
                } else
                    ret = h->fn(m, ev);
            } else
                h++;
            if (handled)
                break;
        }
        if (!handled) {
            StarRec_PAL_sprintf(buf, msg_ignored, ev->name);
            CDispatcher_SendInfo2Router(m->owner, buf);
        }
    }
    return ret;
}

