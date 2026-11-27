/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaCtrl {
    void *owner;
    char pad4[4];
    int closing;
    void *mutex;
};

struct MediaCtrl_evnt {
    int type;
    char pad4[16];
    const char *name;
};

struct MediaCtrl_evntHandler {
    const char *name;
    int (*fn)(struct MediaCtrl *m, struct MediaCtrl_evnt *ev);
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strncat(char *dst, const char *src, int n) __asm__("FUN_0804840c");

extern struct MediaCtrl_evntHandler MediaCtrl_evntHandlers[] __asm__("d_0838aa1c");

extern const char msg_noEvnt[] __asm__("s_08389000");
extern const char msg_badType[] __asm__("s_08389044");
extern const char msg_mutexWait[] __asm__("s_08389078");
extern const char msg_noFn[] __asm__("s_083890c4");
extern const char msg_unhandled[] __asm__("s_083890fc");
extern const char str_dot[] __asm__("s_0838912c");
extern const char msg_mutexSignal[] __asm__("s_08389130");

int sMCtrl_EvntCommonCallback(struct MediaCtrl *m, struct MediaCtrl_evnt *ev) __asm__("FUN_081fbdac");

int sMCtrl_EvntCommonCallback(struct MediaCtrl *m, struct MediaCtrl_evnt *ev)
{
    int ret = 0;
    int handled = 0;
    struct MediaCtrl_evntHandler *h;
    char buf[128];

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (ev->type != 4) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_mutexWait);
    } else {
        if (m->closing == 0) {
            h = MediaCtrl_evntHandlers;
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
                StarRec_PAL_memset(buf, 0, sizeof(buf));
                ret = 1;
                StarRec_PAL_strcpy(buf, msg_unhandled);
                StarRec_PAL_strncat(buf, ev->name, 127 - StarRec_PAL_strlen(buf));
                StarRec_PAL_strncat(buf, str_dot, 127 - StarRec_PAL_strlen(buf));
                CDispatcher_SendError2Router(m->owner, buf);
            }
        }
        if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mutexSignal);
        }
    }
    return ret;
}
