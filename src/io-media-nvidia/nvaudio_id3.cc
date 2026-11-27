/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
    int dsp_users;
    int dsp_busy;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(lvl, fmt, ...) \
    if (DBG->verbose > (lvl)) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct nv_player {
    char pad[0x0c];
};

struct track_info {
    char pad[44];
    unsigned flags;
};

struct nv_track {
    char pad[0xbc];
    struct track_info a;
    char pad2[0xfc - 0xec];
    struct track_info b;
    char *tags[16];
    char meta[24];
};

struct nv_metadata {
    char *tags[16];
    char meta[24];
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_dsp_mutex[] __asm__("s_082981bc");
extern const char msg_dsp_cond[] __asm__("s_0829823c");
extern const char msg_wait_idle[] __asm__("s_082981b0");
extern const char msg_wait_idle_end[] __asm__("s_08298250");
extern const char msg_set_busy[] __asm__("s_08298260");
extern const char msg_set_busy_end[] __asm__("s_0829826c");
extern const char msg_clear_busy[] __asm__("s_0829827c");
extern const char msg_clear_busy_end[] __asm__("s_0829828c");
extern const char cmd_a[] __asm__("s_0829829c");
extern const char cmd_b[] __asm__("s_082982a8");
extern const char msg_syncsafe[] __asm__("s_082982b8");
extern const char msg_frame[] __asm__("s_082982cc");
extern const char msg_frame_id[] __asm__("s_082982e0");
extern const char msg_frame_enc[] __asm__("s_08298304");
extern const char msg_frame_data[] __asm__("s_08298320");
extern const char msg_frame_end[] __asm__("s_08298338");
extern const char msg_header[] __asm__("s_0829834c");
extern const char str_id3[] __asm__("s_08298360");
extern const char msg_header_end[] __asm__("s_08298364");
extern const char msg_write[] __asm__("s_08298378");
extern const char msg_write_tag[] __asm__("s_0829838c");
extern const char msg_write_end[] __asm__("s_082983a8");
extern const char msg_set_meta[] __asm__("s_082983bc");
extern const char msg_set_meta_copy[] __asm__("s_082983cc");
extern const char msg_set_meta_tag[] __asm__("s_082983e8");
extern const char msg_set_meta_dup[] __asm__("s_08298404");
extern const char msg_set_meta_free[] __asm__("s_08298420");
extern const char msg_set_meta_end[] __asm__("s_08298464");
extern char dsp_mutex[] __asm__("d_08380778");
extern char dsp_cond[] __asm__("d_08380780");
extern struct nv_player nv_player_obj __asm__("d_08380740");
extern int id3_frame_ids[16] __asm__("d_083807d0");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int pthread_cond_broadcast(void *c);
int write(int fd, const void *buf, int n);
long lseek(int fd, long off, int whence);
unsigned strlen(const char *s);
char *strdup(const char *s);
void free(void *p);
void *memcpy(void *d, const void *s, unsigned n);
}
int nv_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
int nv_wait(void *c, const char *cname, void *m, const char *mname) __asm__("FUN_08062924");
void nv_player_command(struct nv_player *p, void *arg) __asm__("FUN_08063388");

void nv_dsp_wait_idle(void) __asm__("FUN_0804fce8");
void nv_dsp_set_busy(void) __asm__("FUN_0804fe18");
void nv_dsp_clear_busy(void) __asm__("FUN_0804ff20");
int nv_devctl(void *ctx, const char *cmd, void *buf, int len) __asm__("FUN_08050038");
int nv_get_outputs(void *g, int *n) __asm__("FUN_080500c0");
unsigned id3_syncsafe(unsigned x) __asm__("FUN_080500d4");
int id3_write_frame(int fd, int id, int len, const char *data) __asm__("FUN_080501c0");
void id3_write_header(int fd, unsigned size) __asm__("FUN_0805040c");
void id3_write(int fd, struct nv_metadata *m) __asm__("FUN_0805053c");
int nv_track_set_metadata(struct nv_track *t, struct nv_metadata *m, void *x) __asm__("FUN_0805071c");

void nv_dsp_wait_idle(void)
{
    TRACE(0, fmt_s, msg_wait_idle);
    if (nv_lock(dsp_mutex, msg_dsp_mutex, src_file, 173) == 0) {
        while (DBG->dsp_busy)
            nv_wait(dsp_cond, msg_dsp_cond, dsp_mutex, msg_dsp_mutex);
        nv_unlock(dsp_mutex, msg_dsp_mutex);
    }
    TRACE(0, fmt_s, msg_wait_idle_end);
}

void nv_dsp_set_busy(void)
{
    TRACE(0, fmt_s, msg_set_busy);
    if (nv_lock(dsp_mutex, msg_dsp_mutex, src_file, 183) == 0) {
        DBG->dsp_busy = 1;
        nv_unlock(dsp_mutex, msg_dsp_mutex);
    }
    TRACE(0, fmt_s, msg_set_busy_end);
}

void nv_dsp_clear_busy(void)
{
    TRACE(0, fmt_s, msg_clear_busy);
    if (nv_lock(dsp_mutex, msg_dsp_mutex, src_file, 192) == 0) {
        DBG->dsp_busy = 0;
        pthread_cond_broadcast(dsp_cond);
        nv_unlock(dsp_mutex, msg_dsp_mutex);
    }
    TRACE(0, fmt_s, msg_clear_busy_end);
}

int nv_devctl(void *ctx, const char *cmd, void *buf, int len)
{
    int r = 0;

    if (__builtin_strcmp(cmd, cmd_a) == 0)
        nv_player_command(&nv_player_obj, buf);
    else if (__builtin_strcmp(cmd, cmd_b) == 0)
        nv_player_command(&nv_player_obj, buf);
    else
        return 22;
    return r;
}

int nv_get_outputs(void *g, int *n)
{
    *n = 1;
    return 0;
}

unsigned id3_syncsafe(unsigned x)
{
    unsigned r;
    unsigned m;

    TRACE(0, fmt_s, msg_syncsafe);
    m = 127;
    r = (m & x) | (x & m << 7) << 1 | (x & m << 14) << 2 | (x & m << 21) << 3;
    return (r & 0xff) << 24 | (r & 0xff00) << 8 | (r & 0xff0000) >> 8 | (r & 0xff000000) >> 24;
}

int id3_write_frame(int fd, int id, int len, const char *data)
{
    int flags = 0;
    unsigned size;
    char hdr[4];

    TRACE(0, fmt_s, msg_frame);
    TRACE(1, fmt_s, msg_frame_id);
    write(fd, &id, 4);
    size = id3_syncsafe(len + 4);
    write(fd, &size, 4);
    write(fd, &flags, 2);
    TRACE(1, fmt_s, msg_frame_enc);
    hdr[0] = 3;
    hdr[1] = 0xef;
    hdr[2] = 0xbb;
    hdr[3] = 0xbf;
    write(fd, hdr, 4);
    TRACE(1, fmt_s, msg_frame_data);
    write(fd, data, len);
    TRACE(0, fmt_s, msg_frame_end);
    return len + 14;
}

void id3_write_header(int fd, unsigned size)
{
    short ver = 4;
    char flags = 0;
    unsigned ss;

    TRACE(0, fmt_s, msg_header);
    ss = id3_syncsafe(size);
    write(fd, str_id3, 3);
    write(fd, &ver, 2);
    write(fd, &flags, 1);
    write(fd, &ss, 4);
    TRACE(0, fmt_s, msg_header_end);
}

void id3_write(int fd, struct nv_metadata *m)
{
    int total = 0;
    int i = 16;

    TRACE(0, fmt_s, msg_write);
    lseek(fd, 10, 0);
    while (i) {
        TRACE(5, msg_write_tag, i - 1, m->tags[i - 1]);
        if (m->tags[--i])
            total += id3_write_frame(fd, id3_frame_ids[i], __builtin_strlen(m->tags[i]) + 1, m->tags[i]);
    }
    lseek(fd, 0, 0);
    if (total) {
        id3_write_header(fd, total);
        lseek(fd, 0, 2);
    }
    TRACE(0, fmt_s, msg_write_end);
}

int nv_track_set_metadata(struct nv_track *t, struct nv_metadata *m, void *x)
{
    int i = 16;

    t->a.flags |= 0x4000;
    t->b.flags |= 0x4000;
    TRACE(0, fmt_s, msg_set_meta);
    memcpy(t->meta, m->meta, 24);
    TRACE(5, fmt_s, msg_set_meta_copy);
    while (i) {
        TRACE(5, msg_set_meta_tag, i - 1);
        if (m->tags[--i]) {
            t->tags[i] = strdup(m->tags[i]);
            TRACE(5, msg_set_meta_dup, t->tags[i]);
        } else {
            TRACE(5, msg_set_meta_free, i, t->tags[i]);
            free(t->tags[i]);
            t->tags[i] = 0;
        }
    }
    TRACE(0, fmt_s, msg_set_meta_end);
    return 0;
}
