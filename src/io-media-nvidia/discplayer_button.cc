/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: memset=0x08045954 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__(".set _ZN7nv_syncC1Ev, FUN_080634b0\n.set _ZN7nv_syncD1Ev, FUN_08063508\n.set _ZN7nv_sync4waitEi, FUN_08077a20");

struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACE0(fmt) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self()); \
    else \
        DBG->verbose = DBG->verbose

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

struct dp_event {
    int code;
    int x4;
    int x8;
    int xc;
};

struct dp_nav {
    virtual void v0(), v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8();
    virtual int prev(nv_sync *s);
    virtual int top(nv_sync *s);
    virtual int next(nv_sync *s);
    virtual int set_speed(int speed, nv_sync *s);
    virtual int frame_advance(nv_sync *s);
    virtual int frame_reverse(nv_sync *s);
    virtual int resume(nv_sync *s);
    virtual int cursor_up(nv_sync *s);
    virtual int cursor_down(nv_sync *s);
    virtual int cursor_left(nv_sync *s);
    virtual int cursor_right(nv_sync *s);
    virtual int enter(nv_sync *s);
    virtual void v21(), v22();
    virtual int pause_on(nv_sync *s);
    virtual int pause_off(nv_sync *s);
    virtual void v25(), v26(), v27(), v28(), v29(), v30(), v31(), v32(), v33(), v34(), v35(), v36(), v37(), v38(), v39(), v40(), v41(), v42();
    virtual int menu(int id, nv_sync *s);
};

struct dp_nav_src {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual dp_nav *get();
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
    char pad0[0x84 - 0x30];
    void *player;
    char pad1[0x1a8 - 0x88];
    unsigned play_state;
    char pad2[0x1f0 - 0x1ac];
    int pml_wait;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_stop_mutex[] __asm__("s_0829cae4");
extern const char msg_not_playing[] __asm__("s_0829e8b8");
extern const char msg_pml_wait[] __asm__("s_0829e894");
extern const char msg_play_eq[] __asm__("s_0829eae4");
extern const char msg_pause_on[] __asm__("s_0829eb5c");
extern const char msg_pause_off[] __asm__("s_0829eb70");
extern const char msg_iom_event[] __asm__("s_0829e4dc");
extern const char msg_button_failed[] __asm__("s_0829eb88");
extern const char str_next[] __asm__("s_0829e8f0");
extern const char str_prev[] __asm__("s_0829e900");
extern const char str_top[] __asm__("s_0829e910");
extern const char str_cursor_left[] __asm__("s_0829e920");
extern const char str_cursor_right[] __asm__("s_0829e938");
extern const char str_cursor_up[] __asm__("s_0829e950");
extern const char str_cursor_down[] __asm__("s_0829e964");
extern const char str_enter[] __asm__("s_0829e97c");
extern const char str_return[] __asm__("s_0829e98c");
extern const char str_group[] __asm__("s_0829e9a0");
extern const char str_menu_title[] __asm__("s_0829e9b0");
extern const char str_menu_root[] __asm__("s_0829e9c8");
extern const char str_menu_subtitle[] __asm__("s_0829e9dc");
extern const char str_menu_audio[] __asm__("s_0829e9f4");
extern const char str_menu_angle[] __asm__("s_0829ea0c");
extern const char str_menu_pit[] __asm__("s_0829ea24");
extern const char str_repeat_off[] __asm__("s_0829ea38");
extern const char str_chapter[] __asm__("s_0829ea50");
extern const char str_repeate_title[] __asm__("s_0829ea64");
extern const char str_repeat_disk[] __asm__("s_0829ea7c");
extern const char str_repeat_ab_off[] __asm__("s_0829ea94");
extern const char str_repeat_ab_point_a[] __asm__("s_0829eaac");
extern const char str_repeat_ab_point_b[] __asm__("s_0829eac8");
extern const char str_resume[] __asm__("s_0829eb08");
extern const char str_frame_advance[] __asm__("s_0829eb1c");
extern const char str_frame_reverse[] __asm__("s_0829eb34");
extern const char str_pause[] __asm__("s_0829eb4c");

extern "C" {
namespace std {
int printf(const char *fmt, ...);
}
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
void *memset(void *d, int c, unsigned n) throw();
}
using std::printf;
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int nvptr_null(void **p) __asm__("FUN_08077788");
DPlayer *dp_player(void **p) __asm__("FUN_08077c98");
dp_nav_src *nvptr_deref(void **p) __asm__("FUN_080776ec");
int nv_failed(int r) throw() __asm__("FUN_0804f7ec");
int dp_map_error(unsigned hr) __asm__("FUN_08063e20");
void graph_error(void *h, struct dp_event *e, const char *msg, ...) __asm__("FUN_0807c5e0");
const char *nv_strerror(int r) __asm__("FUN_080bbbc0");
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");

int dp_button(struct iom_graph *gr, unsigned button) __asm__("FUN_0806fa08");

int dp_button(struct iom_graph *gr, unsigned button)
{
    int r = 0;
    struct dp_event ev;
    int hr;
    dp_nav *n;

    memset(&ev, 0, 16);
    dp_mutex_lock(gr->stop_mutex, msg_stop_mutex, src_file, 2103);
    if (nvptr_null(&gr->player) || gr->play_state <= 1) {
        ev.code = 0x20002;
        graph_error(gr->err_handle, &ev, msg_not_playing);
        dp_mutex_unlock(gr->stop_mutex, msg_stop_mutex);
        return -1;
    }
    if (gr->pml_wait) {
        ev.code = 0x30003;
        graph_error(gr->err_handle, &ev, msg_pml_wait);
        dp_mutex_unlock(gr->stop_mutex, msg_stop_mutex);
        return -1;
    }
    hr = 0;
    n = nvptr_deref(&dp_player(&gr->player)->m_nav)->get();
    nv_sync sync;
    switch (button) {
    case 0:
        TRACE(fmt_line, str_next);
        hr = sync.wait(n->next(&sync));
        break;
    case 1:
        TRACE(fmt_line, str_prev);
        hr = sync.wait(n->prev(&sync));
        break;
    case 2:
        TRACE(fmt_line, str_top);
        hr = sync.wait(n->top(&sync));
        break;
    case 3:
        TRACE(fmt_line, str_cursor_left);
        hr = sync.wait(n->cursor_left(&sync));
        break;
    case 4:
        TRACE(fmt_line, str_cursor_right);
        hr = sync.wait(n->cursor_right(&sync));
        break;
    case 5:
        TRACE(fmt_line, str_cursor_up);
        hr = sync.wait(n->cursor_up(&sync));
        break;
    case 6:
        TRACE(fmt_line, str_cursor_down);
        hr = sync.wait(n->cursor_down(&sync));
        break;
    case 7:
        TRACE(fmt_line, str_enter);
        hr = sync.wait(n->enter(&sync));
        break;
    case 8:
        TRACE(fmt_line, str_return);
        hr = sync.wait(n->resume(&sync));
        break;
    case 9:
        TRACE(fmt_line, str_group);
        break;
    case 10:
        TRACE(fmt_line, str_menu_title);
        sync.wait(n->set_speed(0x10000, &sync));
        hr = sync.wait(n->menu(2, &sync));
        break;
    case 11:
        TRACE(fmt_line, str_menu_root);
        sync.wait(n->set_speed(0x10000, &sync));
        hr = sync.wait(n->menu(3, &sync));
        break;
    case 14:
        TRACE(fmt_line, str_menu_subtitle);
        sync.wait(n->set_speed(0x10000, &sync));
        hr = sync.wait(n->menu(4, &sync));
        break;
    case 12:
        TRACE(fmt_line, str_menu_audio);
        sync.wait(n->set_speed(0x10000, &sync));
        hr = sync.wait(n->menu(5, &sync));
        break;
    case 13:
        TRACE(fmt_line, str_menu_angle);
        sync.wait(n->set_speed(0x10000, &sync));
        hr = sync.wait(n->menu(6, &sync));
        break;
    case 15:
        TRACE(fmt_line, str_menu_pit);
        sync.wait(n->set_speed(0x10000, &sync));
        hr = sync.wait(n->menu(7, &sync));
        break;
    case 19:
        TRACE(fmt_line, str_repeat_off);
        break;
    case 20:
        TRACE(fmt_line, str_chapter);
        break;
    case 21:
        TRACE(fmt_line, str_repeate_title);
        break;
    case 22:
        TRACE(fmt_line, str_repeat_disk);
        break;
    case 16:
        TRACE(fmt_line, str_repeat_ab_off);
        break;
    case 17:
        TRACE(fmt_line, str_repeat_ab_point_a);
        break;
    case 18:
        TRACE(fmt_line, str_repeat_ab_point_b);
        break;
    case 27:
        TRACE0(msg_play_eq);
    case 23:
        TRACE(fmt_line, str_resume);
        hr = sync.wait(n->resume(&sync));
        break;
    case 24:
        TRACE(fmt_line, str_frame_advance);
        hr = sync.wait(n->frame_advance(&sync));
        break;
    case 25:
        TRACE(fmt_line, str_frame_reverse);
        hr = sync.wait(n->frame_reverse(&sync));
        break;
    case 26:
        TRACE(fmt_line, str_pause);
        if (gr->play_state == 4) {
            TRACE(fmt_line, msg_pause_on);
            hr = sync.wait(n->pause_on(&sync));
            TRACE(fmt_line, msg_iom_event);
            nv_emit(gr->owner, 4, 0, 0);
        } else if (gr->play_state == 2) {
            TRACE(fmt_line, msg_pause_off);
            hr = sync.wait(n->pause_off(&sync));
            gr->play_state = 4;
            TRACE(fmt_line, msg_iom_event);
            nv_emit(gr->owner, 4, 0, 0);
        }
        break;
    }
    if (nv_failed(hr)) {
        ev.code = dp_map_error(hr);
        graph_error(gr->err_handle, &ev, msg_button_failed, nv_strerror(hr));
        r = -1;
    }
    dp_mutex_unlock(gr->stop_mutex, msg_stop_mutex);
    return r;
}
