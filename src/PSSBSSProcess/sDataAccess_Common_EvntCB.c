/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[0xbc - 0x04];
    int opened;
};

struct DataAccess_evnt {
    int type;
    char pad4[16];
    const char *name;
};

struct DataAccess_evntHandler {
    const char *name;
    int (*fn)(struct DataAccess *m, struct DataAccess_evnt *ev);
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

extern struct DataAccess_evntHandler DataAccess_evntHandlers[] __asm__("d_0826cd4c");

extern const char msg_noEvnt[] __asm__("s_0826c1d8");
extern const char msg_badType[] __asm__("s_0826c21c");
extern const char msg_noFn[] __asm__("s_0826c250");
extern const char msg_notOpen[] __asm__("s_0826c288");
extern const char msg_ignored[] __asm__("s_0826c2ec");

int sDataAccess_Common_EvntCB(struct DataAccess *m, struct DataAccess_evnt *ev) __asm__("FUN_08067868");

int sDataAccess_Common_EvntCB(struct DataAccess *m, struct DataAccess_evnt *ev)
{
    int handled = 0;
    int ret = 0;
    struct DataAccess_evntHandler *h;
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
        h = DataAccess_evntHandlers;
        while (h->name != 0) {
            if (StarRec_PAL_strcmp(h->name, ev->name) == 0) {
                handled = 1;
                if (h->fn == 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_noFn);
                } else if (m->opened == 1)
                    ret = h->fn(m, ev);
                else {
                    CDispatcher_SendInfo2Router(m->owner, msg_notOpen);
                    CDispatcher_SendInfo2Router(m->owner, ev->name);
                }
            } else
                h++;
            if (handled)
                break;
        }
        if (!handled) {
            ret = 1;
            StarRec_PAL_sprintf(buf, msg_ignored, ev->name);
            CDispatcher_SendError2Router(m->owner, buf);
        }
    }
    return ret;
}

