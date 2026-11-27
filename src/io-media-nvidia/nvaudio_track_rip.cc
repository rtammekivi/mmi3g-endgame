/* asmtree-cflags: -O0 -fomit-frame-pointer -nopad */
/* asmtree-syms: _Znwj=0x08045c60 _ZdlPv=0x08045420 free=0x08045e64 __get_errno_ptr=0x08045684 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(lvl, fmt, ...) \
    if (DBG->verbose > (lvl)) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct nv_track;

struct CAudioEncoder {
    CAudioEncoder(struct nv_track *gr);
    virtual ~CAudioEncoder();
    int Encode(const char *path);
    char pad[12];
};

struct nv_player {
    char pad[16];
    CAudioEncoder *m_ripper;
};

struct mixer_io {
    long long ptm;
};

struct track_info {
    char pad[20];
    char *next_path;
    char pad2[28 - 24];
    char *x28;
    char pad3[44 - 32];
    unsigned flags;
    char rest[64 - 48];
};

struct nv_track {
    char pad0[20];
    char stop_mutex[8];
    char pad1[80 - 28];
    int count;
    char pad5[88 - 84];
    struct mixer_io io;
    char pad7[112 - 96];
    struct nv_player *player;
    char pad8[0xbc - 116];
    struct track_info a;
    struct track_info b;
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char msg_disable[] __asm__("s_08299bb0");
extern const char msg_new_ripper[] __asm__("s_08299bc4");
extern const char msg_encode[] __asm__("s_08299bfc");
extern const char msg_no_file[] __asm__("s_08299c38");
extern const char msg_stop_mutex[] __asm__("s_082985e8");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void free(void *p);
int *__get_errno_ptr(void) __attribute__((__const__));
}
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
void nv_io_disable(struct mixer_io *io, int update) __asm__("FUN_0804c878");
void graph_set_error(void *c, int err, const char *msg) __asm__("FUN_08056080");
int nv_failed(int r) throw() __asm__("FUN_0804f7ec");
int nv_track_flush(struct nv_track *t, int all) __asm__("FUN_0805b6d0");

int nv_track_rip(struct nv_track *gr, int x) __asm__("FUN_08058e10");

int nv_track_rip(struct nv_track *gr, int x)
{
    int er;

    if (gr->b.flags & 96) {
        TRACE(0, fmt_s, msg_disable);
        nv_io_disable(&gr->io, 1);
        TRACE(0, fmt_s, msg_new_ripper);
        gr->player->m_ripper = new CAudioEncoder(gr);
        TRACE(0, msg_encode, gr->a.x28);
        er = gr->player->m_ripper->Encode(gr->a.x28);
        if (nv_failed(er)) {
            gr->count = 4;
            free(gr->a.next_path);
            gr->a.next_path = 0;
            nv_track_flush(gr, x);
            if (x)
                graph_set_error(gr, *__get_errno_ptr(), msg_no_file);
            nv_unlock(gr->stop_mutex, msg_stop_mutex);
            return -1;
        }
    }
    return 0;
}

__asm__(".set _ZN13CAudioEncoderC1EP8nv_track, FUN_08052250\n.set _ZN13CAudioEncoder6EncodeEPKc, FUN_08052650");
