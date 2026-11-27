/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[0xc - 4];
    int closing;
    void *mutex;
};

struct PhoneCtrl_evnt {
    int type;
    char pad4[16];
    const char *name;
};

struct PhoneCtrl_evntHandler {
    const char *name;
    int (*fn)(struct PhoneCtrl *m, struct PhoneCtrl_evnt *ev);
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strncat(char *dst, const char *src, int n) __asm__("FUN_0804840c");

extern struct PhoneCtrl_evntHandler PhoneCtrl_evntHandlers[] __asm__("d_08346bc9+0xcb");

extern const char msg_noEvnt[] __asm__("s_083438d4");
extern const char msg_badType[] __asm__("s_08343918");
extern const char msg_mutexWait[] __asm__("s_0834394c");
extern const char msg_noFn[] __asm__("s_08343998");
extern const char msg_unhandled[] __asm__("s_083439d0");
extern const char str_dot[] __asm__("d_083439fd+3");
extern const char msg_mutexSignal[] __asm__("s_08343a04");

int sPCtrl_EvntCommonCallback(struct PhoneCtrl *m, struct PhoneCtrl_evnt *ev) __asm__("FUN_08149c24");

int sPCtrl_EvntCommonCallback(struct PhoneCtrl *m, struct PhoneCtrl_evnt *ev)
{
    int ret = 0;
    int handled = 0;
    struct PhoneCtrl_evntHandler *h;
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
            h = PhoneCtrl_evntHandlers;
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
