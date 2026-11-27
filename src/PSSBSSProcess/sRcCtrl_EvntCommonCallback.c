/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x08 - 4];
    int closing;
    void *mutex;
};

struct RcMsg {
    int type;
    char pad4[0x14 - 4];
    const char *name;
};

struct RcEvnt {
    const char *name;
    int (*fn)(struct RcCtrl *rc, struct RcMsg *msg);
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strncat(char *dst, const char *src, int n) __asm__("FUN_0804840c");
int sRcCtrl_EvntCommonCallback(struct RcCtrl *rc, struct RcMsg *msg) __asm__("FUN_08103314");

extern const struct RcEvnt rcEvnts[] __asm__("d_082f38d0");
extern const char str_dot[] __asm__("d_082f1f18");
extern const char msg_eccInvalid[] __asm__("s_082f1dec");
extern const char msg_eccType[] __asm__("s_082f1e30");
extern const char msg_eccMutexWait[] __asm__("s_082f1e64");
extern const char msg_eccNoFn[] __asm__("s_082f1eb0");
extern const char msg_eccUnhandled[] __asm__("s_082f1ee8");
extern const char msg_eccMutexSignal[] __asm__("s_082f1f1c");

int sRcCtrl_EvntCommonCallback(struct RcCtrl *rc, struct RcMsg *msg)
{
    int failed = 0;
    int found = 0;
    const struct RcEvnt *e;
    char buf[128];

    if (rc == 0) {
        failed = 1;
    } else if (msg == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_eccInvalid);
    } else if (msg->type != 4) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_eccType);
    } else if (StarRec_PAL_MutexWait(rc->mutex) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_eccMutexWait);
    } else {
        if (rc->closing == 0) {
            e = rcEvnts;
            while (!found && e->name != 0) {
                if (StarRec_PAL_strcmp(e->name, msg->name) == 0) {
                    found = 1;
                    if (e->fn == 0) {
                        failed = 1;
                        CDispatcher_SendError2Router(rc->owner, msg_eccNoFn);
                    } else {
                        failed = e->fn(rc, msg);
                    }
                } else {
                    e++;
                }
            }
            if (!found) {
                StarRec_PAL_memset(buf, 0, 128);
                failed = 1;
                StarRec_PAL_strcpy(buf, msg_eccUnhandled);
                StarRec_PAL_strncat(buf, msg->name, 127 - StarRec_PAL_strlen(buf));
                StarRec_PAL_strncat(buf, str_dot, 127 - StarRec_PAL_strlen(buf));
                CDispatcher_SendError2Router(rc->owner, buf);
            }
        }
        if (StarRec_PAL_MutexSignal(rc->mutex) != 0) {
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_eccMutexSignal);
        }
    }
    return failed;
}
