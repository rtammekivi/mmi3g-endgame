/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");
extern char dsp_boot_obj __asm__("d_08382134");

extern "C" void _ZdaPv(void *p);
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

struct Lock {
    int d[2];
};
void lock_ctor(Lock *l, void *m) __asm__("FUN_08165640");
void lock_dtor(Lock *l) __asm__("FUN_08165740");

struct DspBoot {
    int x0;
    int x4;
    int shutdown;
    int state;
};

void dsp_boot_shutdown(DspBoot *d) __asm__("FUN_08143700");
void dsp_boot_run(void *d) __asm__("FUN_081432a0");

void dsp_boot_request_shutdown(DspBoot *d) __asm__("FUN_081438e0");
void dsp_boot_request_shutdown(DspBoot *d)
{
    d->shutdown = 1;
    dsp_boot_shutdown(d);
}

int dsp_boot_state(DspBoot *d) __asm__("FUN_08143900");
int dsp_boot_state(DspBoot *d)
{
    Lock l;
    lock_ctor(&l, d);
    int r = d->state;
    lock_dtor(&l);
    return r;
}

void dsp_boot_trace_tcf(void) __asm__("FUN_08143940");
void dsp_boot_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void dsp_boot_mutex_tcf(void) __asm__("FUN_08143980");
void dsp_boot_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

void dsp_boot_start(void) __asm__("FUN_081439a0");
void dsp_boot_start(void)
{
    dsp_boot_run(&dsp_boot_obj);
}
