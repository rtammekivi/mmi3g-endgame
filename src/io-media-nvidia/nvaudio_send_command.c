/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(fmt, msg)                                                                    \
    do {                                                                                   \
        if (DBG->verbose > 0)                                                              \
            printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg); \
        else                                                                               \
            DBG->verbose = DBG->verbose;                                                   \
    } while (0)

struct a2dp {
    char pad0[0x10];
    void *filter;
};

extern const char fmt_trace[] __asm__("s_0829819c");
extern const char msg_nvaudio_send_command[] __asm__("s_0829affc");
extern const char MM_WMS_NEXT[] __asm__("s_0829b014");
extern const char MM_WMS_PREV[] __asm__("s_0829b020");
extern const char msg_end_nvaudio_send_command[] __asm__("s_0829b02c");

long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int MmSetResourceValue(void *filter, const char *name, void *value);
void a2dp_flush_request(struct a2dp *c, int reason);

int nVAudio_send_command(struct a2dp *c, int cmd) __asm__("FUN_080604bc");

int nVAudio_send_command(struct a2dp *c, int cmd)
{
    TRACE(fmt_trace, msg_nvaudio_send_command);
    if (c->filter) {
        const char *res = 0;

        switch (cmd) {
        default:
            return 0x30;
        case 0:
            res = MM_WMS_NEXT;
            break;
        case 1:
            res = MM_WMS_PREV;
            break;
        }
        if (res) {
            MmSetResourceValue(c->filter, res, 0);
            a2dp_flush_request(c, cmd + 1);
        }
    }
    TRACE(fmt_trace, msg_end_nvaudio_send_command);
    return 0;
}

struct value {
    char pad[0x7c];
    int value;
};

int value_set(struct value *v, int x) __asm__("FUN_080605e0");

int value_set(struct value *v, int x)
{
    v->value = x;
    return 0;
}

int value_get(struct value *v, int *x) __asm__("FUN_080605f8");

int value_get(struct value *v, int *x)
{
    *x = v->value;
    return 0;
}
