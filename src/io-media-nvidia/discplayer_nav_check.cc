/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__(".set _ZN7nv_syncC1Ev, FUN_080634b0\n.set _ZN7nv_syncD1Ev, FUN_08063508\n.set _ZN7nv_sync4waitEi, FUN_08077a20");
__asm__(".set _ZN7NvQuad4C1Ev, FUN_08063008\n.set _ZN8OpenConfC1Ev, FUN_08113500");

struct dbg {
    char pad[0x38];
    int verbose;
};

struct nv_cfg {
    unsigned short country;
    unsigned char level;
    char x3;
    char lang[2];
    char sp_lang[2];
    char au_lang[2];
};

#define DBG ((volatile struct dbg *)0x08380734)
#define CFG ((struct nv_cfg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACE(fmt, ...) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct nv_sync {
    nv_sync();
    ~nv_sync();
    int wait(int hr);
    int x0;
    char mutex[8];
    char cond[8];
};

struct NvQuad4 {
    NvQuad4() throw();
    int x0;
    int x4;
    int x8;
    int xc;
};

struct OpenConf {
    OpenConf();
    int mode;
    short lang;
    short def_lang;
    char pad0[32 - 8];
    short country;
    short pad1;
    int level;
    int x28;
    char pad2[80 - 44];
    short au_lang;
    short pad3;
    char pad4[88 - 84];
    short sp_lang;
    short pad5;
    char pad6[96 - 92];
    unsigned char x60;
    char pad7[100 - 97];
    int x64;
    int x68;
    int x6c;
    int x70;
    int x74;
    int x78;
    int x7c;
    int x80;
};

struct dp_nav {
    virtual int open(OpenConf *c, const char *path, nv_sync *s);
};

struct dp_nav_src {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual dp_nav *get();
    virtual void v5();
    virtual int set_audio_conf(NvQuad4 &q);
};

struct DPlayer {
    char pad[12];
    void *m_nav;
};

struct iom_graph {
    int x0;
    int x4;
    unsigned long long track;
    void *owner;
    void *err_handle;
    char gr_mutex[8];
    char event_mutex[8];
    char stop_mutex[8];
    char pad0[0x48 - 0x30];
    char *name;
    int x4c;
    char io[0x68 - 0x50];
    char pad1[0x78 - 0x68];
    int audio;
    unsigned state;
    int x80;
    void *player;
    char pad2[0x1a8 - 0x88];
    unsigned play_state;
    char pad3[0x210 - 0x1ac];
    int width;
    int height;
    short aspect_x;
    short aspect_y;
    char pad4[0x248 - 0x21c];
    int busy;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_nav_check_in[] __asm__("s_0829d9a8");
extern const char msg_no_player[] __asm__("s_0829d9b8");
extern const char msg_nav_check_mutex[] __asm__("s_0829d9dc");
extern const char msg_create_nav[] __asm__("s_0829d9f0");
extern const char msg_set_audio_conf[] __asm__("s_0829da2c");
extern const char msg_audio_conf_failed[] __asm__("s_0829da50");
extern const char msg_subpict_lang[] __asm__("s_0829da94");
extern const char msg_parental[] __asm__("s_0829dac4");
extern const char msg_open[] __asm__("s_0829db0c");
extern const char msg_nav_check_failed[] __asm__("s_0829db50");
extern const char msg_play_state[] __asm__("s_0829db64");
extern const char msg_nav_check_ok[] __asm__("s_0829db98");
extern char nav_check_mutex[] __asm__("d_082c4730");

extern "C" {
namespace std {
int printf(const char *fmt, ...);
}
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
}
using std::printf;
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int nvptr_null(void **p) __asm__("FUN_08077788");
void *nvptr_get(void **p) __asm__("FUN_0807774c");
void **nvptr_addr(void **p) __asm__("FUN_0807779c");
DPlayer *dp_player(void **p) __asm__("FUN_08077c98");
dp_nav_src *nvptr_deref(void **p) __asm__("FUN_080776ec");
void nvptr_reset(void **pp) __asm__("FUN_080777f8");
void *nvptr_assign(void **pp, void *q) __asm__("FUN_0807782a");
int nv_failed(int r) throw() __asm__("FUN_0804f7ec");
int dp_map_error(unsigned hr) __asm__("FUN_08063e20");
void nv_io_enable(void *io, int update) __asm__("FUN_0804c6f8");
void nv_io_disable(void *io, int update) __asm__("FUN_0804c878");
void nv_dsp_wait_idle(void) __asm__("FUN_0804fce8");
void dp_dsp_reset_check(void *io) __asm__("FUN_08063d24");
int create_dvd_nav(void *player, void **nav) __asm__("FUN_080d0780");

int dp_navcheck(struct iom_graph *gr) __asm__("FUN_0806a068");

int dp_navcheck(struct iom_graph *gr)
{
    int er;
    dp_nav *n;
    int mode;

    TRACE(fmt_line, msg_nav_check_in);
    if (nvptr_null(&gr->player)) {
        TRACE(fmt_line, msg_no_player);
        return 0x80002;
    }
    dp_mutex_lock(nav_check_mutex, msg_nav_check_mutex, src_file, 1245);
    TRACE(fmt_line, msg_create_nav);
    nv_io_enable(gr->io, 0);
    nv_dsp_wait_idle();
    er = create_dvd_nav(nvptr_get(&gr->player), nvptr_addr(&dp_player(&gr->player)->m_nav));
    if (nv_failed(er)) {
        dp_mutex_unlock(nav_check_mutex, msg_nav_check_mutex);
        return 0x10004;
    }
    gr->state |= 1;
    n = nvptr_deref(&dp_player(&gr->player)->m_nav)->get();
    mode = 0;
    OpenConf conf;
    NvQuad4 quad;
    quad.xc = gr->audio;
    TRACE(fmt_line, msg_set_audio_conf);
    er = nvptr_deref(&dp_player(&gr->player)->m_nav)->set_audio_conf(quad);
    if (nv_failed(er)) {
        nvptr_reset(&gr->player);
        nvptr_assign(&gr->player, 0);
        TRACE(fmt_line, msg_audio_conf_failed);
        nv_io_disable(gr->io, 0);
        dp_dsp_reset_check(gr->io);
        dp_mutex_unlock(nav_check_mutex, msg_nav_check_mutex);
        return dp_map_error(er);
    }
    if (mode == 2) {
        conf.mode = 2;
        conf.x68 = 0;
    } else if (mode == 1) {
        conf.mode = 2;
        conf.x68 = 1;
    } else {
        conf.mode = 1;
    }
    gr->width = 800;
    gr->height = 480;
    gr->aspect_x = 16;
    gr->aspect_y = 9;
    conf.x60 = 0;
    conf.x64 = 0;
    conf.lang = CFG->lang[0] << 8 | CFG->lang[1];
    conf.au_lang = CFG->au_lang[0] << 8 | CFG->au_lang[1];
    conf.sp_lang = CFG->sp_lang[0] << 8 | CFG->sp_lang[1];
    conf.def_lang = 0x656e;
    conf.country = CFG->country;
    conf.level = CFG->level ? CFG->level : 8;
    conf.x28 = 0;
    conf.x6c = 1;
    conf.x70 = 1;
    conf.x74 = 1;
    conf.x78 = 1;
    conf.x7c = 1;
    conf.x80 = 1;
    nv_sync sync;
    TRACE(msg_subpict_lang, CFG->sp_lang[0], CFG->sp_lang[1]);
    TRACE(msg_parental, CFG->country >> 8, CFG->country & 0xff, CFG->level);
    gr->busy++;
    TRACE(msg_open, gr->name);
    er = sync.wait(n->open(&conf, gr->name, &sync));
    pthread_mutex_lock(gr->gr_mutex);
    gr->busy--;
    pthread_mutex_unlock(gr->gr_mutex);
    if (nv_failed(er))
        er = sync.wait(n->open(&conf, gr->name, &sync));
    if (nv_failed(er)) {
        TRACE(fmt_line, msg_nav_check_failed);
        TRACE(msg_play_state, gr->play_state);
        nvptr_reset(&gr->player);
        nvptr_assign(&gr->player, 0);
        nv_io_disable(gr->io, 0);
        dp_dsp_reset_check(gr->io);
        dp_mutex_unlock(nav_check_mutex, msg_nav_check_mutex);
        return dp_map_error(er);
    }
    TRACE(fmt_line, msg_nav_check_ok);
    gr->state |= 2;
    dp_mutex_unlock(nav_check_mutex, msg_nav_check_mutex);
    return 0;
}
