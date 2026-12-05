/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c strcpy=0x08044fb8 strcat=0x080455a0 system=0x080452e8 getenv=0x08045198 unlink=0x08045768 */
extern "C" void *_Znaj(unsigned int n);
extern "C" int atexit(void (*f)(void));
extern "C" char *strcpy(char *d, const char *s);
extern "C" char *strcat(char *d, const char *s);
extern "C" int system(const char *cmd);
extern "C" char *getenv(const char *name);
extern "C" int unlink(const char *path);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");
void dsp_iface_trace_tcf(void) __asm__("FUN_08142720");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf((char *)_Znaj(0x2000)) {}
};

inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(dsp_iface_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_crash[] __asm__("s_082b3560");
extern const char s_stop_player[] __asm__("s_082b3594");
extern const char s_fini[] __asm__("s_082b35ac");
extern const char s_loader_done[] __asm__("s_082b35c0");
extern const char s_rm_done[] __asm__("s_082b35dc");
extern const char s_slay_nl[] __asm__("s_082b35f4");
extern const char s_slay[] __asm__("s_082b3608");
extern const char s_loader_env[] __asm__("s_082b361c");
extern const char s_driver_env[] __asm__("s_082b3634");
extern const char s_fw_env[] __asm__("s_082b364c");
extern const char s_codecs[] __asm__("s_082b3660");
extern const char s_loader_cmd[] __asm__("s_082b3674");
extern const char s_nl[] __asm__("s_082b3688");
extern const char s_driver[] __asm__("s_082b368c");
extern const char s_start_player[] __asm__("s_082b3698");

struct DspCmd {
    int cmd;
    void *sync;
    int x8;
    int xc;
    int x10;
};

struct DspCmdQueue {
    int d[12];
};

struct DspPlayer {
    virtual void Stop();
    virtual void Start();
};

struct DspBoot;
DspBoot *dsp_boot_instance() __asm__("FUN_081433c0");
void dsp_boot_request_shutdown(DspBoot *d) __asm__("FUN_081438e0");
int fp_dsp_boot(DspBoot *d) __asm__("FUN_081434c0");
void *dsp_boot_state(DspBoot *d) __asm__("FUN_08143900");
int dsp_watch_alive(void *w) __asm__("FUN_081456c0");
int dsp_watch_release(void *w) __asm__("FUN_08145740");
void nedl_signal(void *sync) __asm__("FUN_08165a80");
int dsp_cmd_queue_get(DspCmdQueue *q, DspCmd *v, int timeout) __asm__("FUN_08142f00");

struct HealthMonitor {
    typedef int (HealthMonitor::*Handler)(DspCmd *c);
    void *vptr;
    int x4[15];
    DspCmdQueue queue;
    void *ivptr;
    Handler handlers[5];
    char pad9c[180 - 156];
    int enabled;
    void *dsp;
    DspPlayer *player;
};

int health_monitor_thread_proc(HealthMonitor *m) __asm__("FUN_08141b80");
int health_monitor_thread_proc(HealthMonitor *m)
{
    DspCmd c;
    char fw[256];
    char cmd[512];
    int done = 0;
    c.sync = 0;
    c.xc = 1;
    c.cmd = 4;
    do {
        if (dsp_cmd_queue_get(&m->queue, &c, 0x1400)) {
            done = (m->*m->handlers[c.cmd])(&c);
            if (c.sync)
                nedl_signal(c.sync);
        } else if (!dsp_watch_alive(m->dsp)) {
            m->enabled = 0;
            nv_trace_print(nv_trace_get(), 3, s_crash);
            dsp_watch_release(m->dsp);
            nv_trace_print(nv_trace_get(), 3, s_stop_player);
            m->player->Stop();
            nv_trace_print(nv_trace_get(), 3, s_fini);
            dsp_boot_request_shutdown(dsp_boot_instance());
            unlink(s_loader_done);
            unlink(s_rm_done);
            nv_trace_print(nv_trace_get(), 3, s_slay_nl);
            system(s_slay);
            char *loader = getenv(s_loader_env);
            char *driver = getenv(s_driver_env);
            char *fwdir = getenv(s_fw_env);
            if (fwdir) {
                strcpy(fw, fwdir);
                strcat(fw, s_codecs);
            } else {
                strcpy(fw, "/etc/nvDspCodecs.elf");
            }
            if (loader) {
                strcpy(cmd, loader);
                strcat(cmd, s_loader_cmd);
                strcat(cmd, fw);
            } else {
                strcpy(cmd, "/sbin/NvElfLoader -f /etc/nvDspCodecs.elf");
            }
            nv_trace_print(nv_trace_get(), 3, cmd);
            nv_trace_print(nv_trace_get(), 3, s_nl);
            system(cmd);
            if (driver) {
                strcpy(cmd, driver);
                strcat(cmd, s_driver);
            } else {
                strcpy(cmd, "/usr/bin/devg-NVTS");
            }
            nv_trace_print(nv_trace_get(), 3, cmd);
            nv_trace_print(nv_trace_get(), 3, s_nl);
            system(cmd);
            nv_trace_print(nv_trace_get(), 3, s_fini);
            fp_dsp_boot(dsp_boot_instance());
            m->dsp = dsp_boot_state(dsp_boot_instance());
            nv_trace_print(nv_trace_get(), 3, s_start_player);
            m->player->Start();
            m->enabled = 1;
        }
    } while (!done);
    return 0;
}
