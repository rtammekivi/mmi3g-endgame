/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
};

struct Phonebook_evnt {
    int type;
    char pad4[16];
    const char *name;
};

struct Phonebook_evntHandler {
    const char *name;
    int (*fn)(struct Phonebook *m, struct Phonebook_evnt *ev);
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

extern struct Phonebook_evntHandler Phonebook_evntHandlers[] __asm__("d_08260140");

extern const char msg_noEvnt[] __asm__("s_0825b11c");
extern const char msg_badType[] __asm__("s_0825b15c");
extern const char msg_noFn[] __asm__("s_0825b190");
extern const char msg_ignored[] __asm__("s_0825b1c8");

int sPhonebook_Common_EvntCB(struct Phonebook *m, struct Phonebook_evnt *ev) __asm__("FUN_0805d460");

int sPhonebook_Common_EvntCB(struct Phonebook *m, struct Phonebook_evnt *ev)
{
    int handled = 0;
    int ret = 0;
    struct Phonebook_evntHandler *h;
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
        h = Phonebook_evntHandlers;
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

