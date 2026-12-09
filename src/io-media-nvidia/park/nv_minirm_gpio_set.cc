/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct gt_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern gt_trace gt_trace_obj __asm__("d_083807ac");
extern char gt_trace_guard __asm__("d_0838079c");

void gt_trace_print(gt_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void gt_trace_nop(gt_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void gt_trace_tcf(void) __asm__("FUN_08228a40");

static inline gt_trace *gt_trace_get(void)
{
    if (__builtin_expect(gt_trace_guard == 0, 0)) {
        gt_trace *t = &gt_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        gt_trace_guard = 1;
        atexit(gt_trace_tcf);
    }
    return &gt_trace_obj;
}

extern const char gt_s_gpio_write[] __asm__("s_082bc834");
extern const char gt_s_gpio_failed[] __asm__("s_082bc854");
extern const char gt_s_gpio_invalid[] __asm__("s_082bc87c");

struct gt_rm_handle {
    int x0;
    int x4;
    int client;
};

struct gt_rm_dev {
    char pad[64];
    gt_rm_handle rm;
};

struct gt_rm_gpio {
    unsigned int gpio;
    int x4;
    int state;
    gt_rm_gpio(unsigned int a, int b, int c) : gpio(a), x4(b), state(c) {}
};

int gt_rm_control(int client, int handle, int op, void *msg) __asm__("FUN_0815b940");

int gt_rm_set_gpio(gt_rm_dev *d, unsigned int gpio, int state) __asm__("FUN_082288a0");
int gt_rm_set_gpio(gt_rm_dev *const d, unsigned int gpio, int state)
{
    if (__builtin_expect(gpio > 9, 0)) {
        gt_trace_print(gt_trace_get(), 1, gt_s_gpio_invalid, 9);
        return 0x8000000a;
    }
    int off = state == 0;
    register int on __asm__ ("r1") = !off;
    const gt_rm_gpio &g = gt_rm_gpio(gpio, 0, on);
    gt_trace_nop(gt_trace_get(), 3, gt_s_gpio_write, g.gpio, g.state);
    register int op __asm__ ("r6") = 15;
    int err = gt_rm_control(d->rm.client, 0x10000000, op, (void *)&g);
    if (__builtin_expect(err != 0, 0)) {
        gt_trace_print(gt_trace_get(), 1, gt_s_gpio_failed, err);
        return 0x8000000a;
    }
    return 0;
}
