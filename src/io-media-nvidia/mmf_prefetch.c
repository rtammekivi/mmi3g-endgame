/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: MmSetResourceValue=0x08086d40 MmEventSubscribe=0x080843e0 pthread_mutex_init=0x08045d14 pthread_mutex_destroy=0x08045c3c */
struct mmf_play {
    void *mm;
    void *graph;
    int state;
    unsigned lwm;
    unsigned hwm;
    void (*cb)(void *arg, void *x4, unsigned err);
    void *cb_arg;
    int mode;
    char mutex[1];
};

extern const char str_mmf[] __asm__("s_082a18d0");
extern const char str_lwm_mode[] __asm__("s_082a1ca0");
extern const char str_hwm_mode[] __asm__("s_082a1cb4");
extern const char msg_no_mutex[] __asm__("s_082a1cc8");
extern const char msg_no_subscribe[] __asm__("s_082a1cec");
extern const char msg_no_hwm[] __asm__("s_082a1d1c");
extern const char msg_no_lwm[] __asm__("s_082a1d5c");

void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int MmSetResourceValue(void *mm, const char *name, void *value);
int MmEventSubscribe(void *graph, int ev, void (*fn)(), void *arg);
int pthread_mutex_init(void *m, const void *attr);
int pthread_mutex_destroy(void *m);
void mmf_error_event() __asm__("FUN_08082dc0");

int mmf_prefetch_init(struct mmf_play *p) __asm__("FUN_08082f80");
int mmf_prefetch_fini(struct mmf_play *p) __asm__("FUN_08083140");

int mmf_prefetch_init(struct mmf_play *p)
{
    int r = -1;

    switch (p->state) {
    case 1:
        p->hwm |= 12;
        p->mode = 1;
        break;
    case 2:
        p->lwm |= 3;
        p->mode = 1;
        break;
    case 3:
        p->hwm |= 4;
        p->lwm |= 2;
        p->mode = 1;
        break;
    default:
        p->mode = 4;
    }
    if (MmSetResourceValue(p->graph, str_lwm_mode, &p->lwm) == 0) {
        if (MmSetResourceValue(p->graph, str_hwm_mode, &p->hwm) == 0) {
            if (MmEventSubscribe(p->graph, 5, mmf_error_event, p) == 0) {
                r = pthread_mutex_init(p->mutex, 0);
                if (r) {
                    io_log(str_mmf, 2, msg_no_mutex, r);
                    r = -1;
                }
            } else
                io_log(str_mmf, 2, msg_no_subscribe);
        } else
            io_log(str_mmf, 2, msg_no_hwm);
    } else
        io_log(str_mmf, 2, msg_no_lwm);
    return r;
}

int mmf_prefetch_fini(struct mmf_play *p)
{
    return pthread_mutex_destroy(p->mutex);
}
