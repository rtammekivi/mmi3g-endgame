/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: MmFindFilter=0x08087640 MmAcquireInputChannel=0x08087ac0 MmAttachChannels=0x08085800 MmAcquireOutputChannel=0x08087a00 MmDestroyFilter=0x08084c60 MmSetResourceValue=0x08086d40 MmEventSubscribe=0x080843e0 pthread_mutex_init=0x08045d14 pthread_mutex_destroy=0x08045c3c */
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
extern const char str_queue_filter[] __asm__("s_082a1d98");
extern const char str_prio_base[] __asm__("s_082a1da8");
extern const char msg_no_prio_base[] __asm__("s_082a1dc8");
extern const char str_prio_inc[] __asm__("s_082a1df4");
extern const char msg_no_prio_inc[] __asm__("s_082a1e18");
extern const char msg_no_attach[] __asm__("s_082a1e4c");
extern const char msg_no_output[] __asm__("s_082a1e74");
extern const char str_queue_size[] __asm__("s_082a1e9c");
extern const char msg_no_input[] __asm__("s_082a1eac");
extern const char msg_no_queue[] __asm__("s_082a1ed0");

void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int MmSetResourceValue(void *mm, const char *name, void *value);
int MmEventSubscribe(void *graph, int ev, void (*fn)(), void *arg);
int pthread_mutex_init(void *m, const void *attr);
int pthread_mutex_destroy(void *m);
void mmf_error_event() __asm__("FUN_08082dc0");
void *MmFindFilter(void *graph, const char *name);
void *MmAcquireInputChannel(void *f, int n);
int MmAttachChannels(void *out, void *in);
void *MmAcquireOutputChannel(void *f, int n);
int MmDestroyFilter(void *f);

void *mmf_add_queue(void *graph, void *out, int size, int prio, void **pflt) __asm__("FUN_08083160");

void *mmf_add_queue(void *graph, void *out, int size, int prio, void **pflt)
{
    void *f = 0;
    void *ch;

    if (pflt)
        *pflt = 0;
    f = MmFindFilter(graph, str_queue_filter);
    if (f == 0)
        goto nofilter;
    if (MmSetResourceValue(f, str_prio_base, &prio))
        io_log(str_mmf, 7, msg_no_prio_base);
    prio = 0;
    if (MmSetResourceValue(f, str_prio_inc, &prio))
        io_log(str_mmf, 7, msg_no_prio_inc);
    ch = MmAcquireInputChannel(f, 0);
    if (ch) {
        if (MmAttachChannels(out, ch))
            io_log(str_mmf, 2, msg_no_attach);
        else if ((out = MmAcquireOutputChannel(f, 0)) == 0)
            io_log(str_mmf, 2, msg_no_output);
        else {
            MmSetResourceValue(f, str_queue_size, &size);
            goto done;
        }
    } else
        io_log(str_mmf, 2, msg_no_input);
    MmDestroyFilter(f);
    return 0;
nofilter:
    io_log(str_mmf, 2, msg_no_queue);
    return 0;
done:
    if (pflt)
        *pflt = f;
    return out;
}
