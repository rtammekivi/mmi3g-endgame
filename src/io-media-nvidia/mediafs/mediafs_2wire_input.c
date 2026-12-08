/* asmtree-cflags: -gcc=2.95 -O1 */
#include "mediafs.h"

extern const char s_2wire[] __asm__("s_08296560");
extern const char s_prio[] __asm__("s_082968bc");
extern const char s_missing[] __asm__("s_082968d0");
extern const char s_no_mutex[] __asm__("s_0829690c");
extern const char s_no_class[] __asm__("s_08296930");
extern const char s_cleanup[] __asm__("s_08296958");
extern const char s_signal_failed[] __asm__("s_082965b4");
extern const char s_set_device[] __asm__("s_08296994");
extern const char s_inval[] __asm__("s_082965dc");
extern const char s_nosup[] __asm__("s_08296608");
extern const char s_io[] __asm__("s_08296638");
extern const char s_unavail[] __asm__("s_08296654");
extern const char s_gone2[] __asm__("s_08296670");
extern const char s_timedout[] __asm__("s_0829668c");
extern const char s_unknown[] __asm__("s_082966bc");
extern const char s_lock_failed[] __asm__("s_08296588");
extern const char s_apply_failed[] __asm__("s_082969b0");
extern const char s_empty[] __asm__("s_082969d0");
extern const char s_mixer_problem[] __asm__("s_082969f0");
extern const char s_invalid[] __asm__("s_08296a0c");
extern const char s_apply_volume[] __asm__("s_08296a20");
extern const char s_play[] __asm__("s_08296a38");

struct mfs_dll {
    int x0;
    int x4;
    int x8;
    void *config;
};


void *malloc(unsigned n);
void free(void *p);
long strtol(const char *s, char **end, int base);
int pthread_mutex_init(struct pthread_mutex *m, const void *attr);
int pthread_mutex_destroy(struct pthread_mutex *m);

void mfs_log(const char *mod, int level, const char *fmt, ...) __asm__("FUN_0807c420");
const char *config_get(void *config, const char *key) __asm__("FUN_080781c0");


int pthread_cond_init(struct pthread_cond *c, const void *attr);
int pthread_cond_destroy(struct pthread_cond *c);
int pthread_cond_signal(struct pthread_cond *c);
int pthread_mutex_lock(struct pthread_mutex *m);
int pthread_mutex_unlock(struct pthread_mutex *m);
int pthread_join(int tid, void **ret);
void *calloc(unsigned n, unsigned size);
int snd_pcm_plugin_flush(int h, int ch);
int snd_mixer_close(int h);
int snd_pcm_close(int h);
int mfs_resume(struct mfs *m) __asm__("FUN_080466a0");
int FUN_0807dbe0(struct pthread_mutex *m, struct pthread_cond *c, void *t);
void FUN_0807d800(int h, struct mfs_info *info, int n);
int FUN_0807eca0(int);
void FUN_0807e240(int);
void FUN_0807e080(int);
void FUN_0807dc80(int);
int FUN_0807b580(int h, int cmd, void *buf, int len);
int strncmp(const char *a, const char *b, unsigned n);
char *strncpy(char *d, const char *s, unsigned n);
void mfs_error(struct mfs *m, int code, const char *fmt, ...) __asm__("FUN_0804a7a0");
unsigned short mfs_poll(struct mfs *m, unsigned short mask) __asm__("FUN_08046180");
int mfs_start(struct mfs *m, int mute) __asm__("FUN_08046440");
int mfs_audio_open(struct mfs *m) __asm__("FUN_080465c0");
int mfs_autostart(struct mfs *m) __asm__("FUN_080466e0");
int FUN_0807de00(int h, const char *dev, int timeout);
int mfs_set_device(struct mfs *m, const char *dev) __asm__("FUN_08047460");
int mfs_set_mixer(struct mfs *m, const char *name) __asm__("FUN_08047700");
void *memcpy(void *d, const void *s, unsigned n);
int mfs_set_volume(struct mfs *m, int idx, const void *val) __asm__("FUN_080478a0");
int mfs_get_volume(struct mfs *m, int idx, void *val) __asm__("FUN_080479a0");
int FUN_0807e840(int h, int timeout);
int FUN_0807db00(int h, char **bufs);
int mfs_check(struct mfs *m) __asm__("FUN_08046300");
void mfs_update_size(struct mfs *m) __asm__("FUN_080467e0");
int mfs_play(struct mfs *m) __asm__("FUN_08047a80");
int mfs_pause(struct mfs *m) __asm__("FUN_08047e20");
extern const char s_not_playing[] __asm__("s_08296a4c");
int FUN_0807eb40(int h, int what, int *val);
extern const char s_restore[] __asm__("s_08296a70");
int FUN_0807eba0(int h, int a, int b);
int mfs_restore_state(struct mfs *m, int a, int b) __asm__("FUN_08048380");
extern const char s_not_playing2[] __asm__("s_08296a8c");
int mfs_get_status(struct mfs *m, struct mfs_stat *out) __asm__("FUN_080486c0");
extern const char s_set_speed[] __asm__("s_08296aa4");
int mfs_set_speed(struct mfs *m, int speed) __asm__("FUN_08048a80");
extern const char s_send_command[] __asm__("s_08296ac4");
int FUN_0807d840(int h, int cmd);
int mfs_send_command(struct mfs *m, int cmd) __asm__("FUN_08048de0");
extern const char s_set_notify[] __asm__("s_08296ae0");
extern const char s_no_seek[] __asm__("s_08296b04");
int mfs_set_time_notify(struct mfs *m, int v) __asm__("FUN_080490a0");
int mfs_get_time_notify(struct mfs *m, int *v) __asm__("FUN_08049180");
int mfs_seek_time(struct mfs *m) __asm__("FUN_08049200");

static inline int mfs_signal(struct mfs *m, const char *who)
{
    int r;

    if ((r = pthread_cond_signal(&m->cond)) != 0) {
        mfs_error(m, 1, s_signal_failed, who, r);
        return -1;
    }
    return 0;
}

static inline int mfs_lock(struct mfs *m)
{
    int r;

    if ((r = pthread_mutex_lock(&m->mutex)) != 0) {
        mfs_error(m, 1, s_lock_failed, r);
        return -1;
    }
    return 0;
}

static inline int mfs_errno(struct mfs *m, int r)
{
    int rc;

    switch (r) {
    case 0:
        rc = 0;
        break;
    case 22:
        rc = -1;
        mfs_error(m, 0x20001, s_inval);
        break;
    case 25:
    case 48:
    case 89:
        rc = -1;
        mfs_error(m, 0x10003, s_nosup);
        break;
    case 5:
        rc = -1;
        mfs_error(m, 0x50000, s_io);
        break;
    case 16:
        rc = -1;
        mfs_error(m, 0x80002, s_unavail);
        break;
    case 9:
        rc = -1;
        mfs_error(m, 0x40001, s_gone2);
        break;
    case 260:
        rc = -1;
        mfs_error(m, 0x50000, s_timedout);
        break;
    default:
        rc = -1;
        mfs_error(m, 1, s_unknown, r);
        break;
    }
    return rc;
}

static inline int mfs_seeking(struct mfs *m)
{
    int r;

    if (m->flags & 0x20)
        r = -1;
    else
        r = 0;
    return r;
}


extern const char s_attach[] __asm__("s_08296b30");
extern const char s_save_url[] __asm__("s_08296b4c");
extern const char s_attached[] __asm__("s_08296b60");
extern const char s_no_device[] __asm__("s_08296b78");
extern const char s_no_input[] __asm__("s_08296bac");
extern const char s_detach_playing[] __asm__("s_08296bc0");

int FUN_0807e120(int h, int a, long long id);
int mfs_tick(struct mfs *m) __asm__("FUN_08046000");

int mfs_attach_input(struct mfs *m, int a, long long id) __asm__("FUN_08049240");
int mfs_detach_input(struct mfs *m) __asm__("FUN_08049420");

int mfs_attach_input(struct mfs *m, int a, long long id)
{
    int r;

    if (mfs_lock(m) != 0)
        return -1;
    if (mfs_seeking(m) != 0) {
        pthread_mutex_unlock(&m->mutex);
        return -1;
    }
    if ((r = FUN_0807e120(m->x34, a, id)) == 0) {
        m->flags = (m->flags | 1) & ~0x10;
        m->xb0 = m->st.id = id;
        if (mfs_tick(m) == -1) {
            pthread_mutex_unlock(&m->mutex);
            return -1;
        }
        if (mfs_signal(m, s_attach) == -1) {
            pthread_mutex_unlock(&m->mutex);
            return -1;
        }
        mfs_poll(m, 0);
    } else if (r == 12)
        mfs_error(m, 0x80001, s_save_url);
    else if (r == 16)
        mfs_error(m, 0x20002, s_attached);
    else if (r == 9)
        mfs_error(m, 0x20002, s_no_device);
    if (r != 0)
        r = -1;
    pthread_mutex_unlock(&m->mutex);
    return r;
}

int mfs_detach_input(struct mfs *m)
{
    int rc;

    if (mfs_lock(m) != 0)
        return -1;
    if (!(m->flags & 1)) {
        mfs_error(m, 0x20002, s_no_input);
        rc = -1;
    } else if (m->state > 1) {
        mfs_error(m, 0x20002, s_detach_playing);
        rc = -1;
    } else {
        m->flags &= ~0x11;
        m->xb0 = m->st.id = 0;
        rc = 0;
        FUN_0807e240(m->x34);
        mfs_poll(m, 0xffff);
    }
    pthread_mutex_unlock(&m->mutex);
    return rc;
}

extern const char s_out_attached[] __asm__("s_08296be4");
extern const char s_pretend[] __asm__("s_08296c00");
extern const char s_no_output[] __asm__("s_08296c2c");


int mfs_get_caps(struct mfs *m, unsigned set, unsigned clr) __asm__("FUN_08049520");
int mfs_attach_output(struct mfs *m, int idx, int *out) __asm__("FUN_08049600");
int mfs_detach_output(struct mfs *m, int idx) __asm__("FUN_080498c0");

int mfs_get_caps(struct mfs *m, unsigned set, unsigned clr)
{
    int caps = 1;

    if (mfs_lock(m) != 0)
        return -1;
    if (!(m->info.attr & 2)) {
        caps |= 12;
        m->flags |= 0x100;
    }
    if (set & 2)
        m->flags |= 8;
    else if (clr & 2)
        m->flags &= ~0x18;
    if (m->flags & 8)
        caps |= 2;
    pthread_mutex_unlock(&m->mutex);
    return caps;
}

int mfs_attach_output(struct mfs *m, int idx, int *out)
{
    int r;

    if (mfs_lock(m) != 0)
        return -1;
    if (m->flags & 2) {
        mfs_error(m, 0x20002, s_out_attached);
        pthread_mutex_unlock(&m->mutex);
        return -1;
    }
    if ((m->pcm != 0 || (r = mfs_audio_open(m)) == 0) && (r = mfs_autostart(m)) == 0) {
        m->flags |= 2;
        *out = 0;
    } else {
        mfs_log(s_2wire, 3, s_pretend);
        m->flags |= 2;
        *out = 0;
        r = 0;
    }
    pthread_mutex_unlock(&m->mutex);
    return mfs_errno(m, r);
}

int mfs_detach_output(struct mfs *m, int idx)
{
    int rc;

    if (mfs_lock(m) != 0)
        return -1;
    if (idx != 0 || !(m->flags & 2)) {
        mfs_error(m, 0x20002, s_no_output);
        rc = -1;
    } else {
        m->flags &= ~2;
        rc = 0;
    }
    pthread_mutex_unlock(&m->mutex);
    return rc;
}

extern const char s_arm_timeout[] __asm__("s_08296c44");

int FUN_0807ed20(int h, int track);

int mfs_set_track(struct mfs *m, int track) __asm__("FUN_080499a0");

int mfs_set_track(struct mfs *m, int track)
{
    int r;

    if (mfs_lock(m) != 0)
        return -1;
    if (mfs_seeking(m) != 0) {
        pthread_mutex_unlock(&m->mutex);
        return -1;
    }
    if ((r = FUN_0807ed20(m->x34, track)) == 0 && (mfs_poll(m, 0xffff) & 1)) {
        FUN_0807b580(m->h, 3, &m->xb0, 8);
        if (m->flags & 8) {
            m->flags &= ~0x10;
            if (FUN_0807db00(m->x34, m->ptra) != 0) {
                m->flags |= 0x10;
                FUN_0807b580(m->h, 14, &m->st.size, 8);
            } else if ((r = mfs_tick(m)) != 0)
                mfs_log(s_2wire, 2, s_arm_timeout);
        }
        mfs_update_size(m);
    }
    pthread_mutex_unlock(&m->mutex);
    return mfs_errno(m, r);
}

struct mfs_blk24 {
    int x[6];
};

struct mfs_blk16 {
    int x[4];
};

int mfs_seek_pos(struct mfs *m) __asm__("FUN_08049ce0");
int mfs_get_stat(struct mfs *m, struct mfs_stat *st, struct mfs_blk24 *b) __asm__("FUN_08049d20");
int mfs_get_times(struct mfs *m, struct mfs_blk16 *b) __asm__("FUN_08049e00");

int mfs_seek_pos(struct mfs *m)
{
    mfs_error(m, 0x10003, s_no_seek);
    return -1;
}

int mfs_get_stat(struct mfs *m, struct mfs_stat *st, struct mfs_blk24 *b)
{
    int rc;

    if (mfs_lock(m) == 0) {
        *st = m->st;
        *b = *(struct mfs_blk24 *)&m->x98;
        pthread_mutex_unlock(&m->mutex);
        rc = 0;
    } else
        rc = -1;
    return rc;
}

int mfs_get_times(struct mfs *m, struct mfs_blk16 *b)
{
    int rc;

    if (mfs_lock(m) == 0) {
        *b = *(struct mfs_blk16 *)&m->sub.x14;
        pthread_mutex_unlock(&m->mutex);
        rc = 0;
    } else
        rc = -1;
    return rc;
}

extern const char s_only_title[] __asm__("s_08296c5c");
extern const char s_chapter_title[] __asm__("s_08296c8c");
extern const char s_only_chapter[] __asm__("s_08296cbc");

int mfs_get_title_info(struct mfs *m, int title, struct mfs_blk16 *b) __asm__("FUN_08049ec0");
int mfs_get_chapter_info(struct mfs *m, int title, int chapter, struct mfs_blk24 *b) __asm__("FUN_08049fa0");

int mfs_get_title_info(struct mfs *m, int title, struct mfs_blk16 *b)
{
    int rc;

    if (mfs_lock(m) != 0)
        return -1;
    if (title != m->x98) {
        mfs_error(m, 0x10003, s_only_title);
        rc = -1;
    } else {
        *b = *(struct mfs_blk16 *)&m->sub.x24;
        rc = 0;
    }
    pthread_mutex_unlock(&m->mutex);
    return rc;
}

int mfs_get_chapter_info(struct mfs *m, int title, int chapter, struct mfs_blk24 *b)
{
    int rc;

    if (mfs_lock(m) != 0)
        return -1;
    if (title != m->x98) {
        mfs_error(m, 0x10003, s_chapter_title);
        rc = -1;
    } else if (chapter != 0) {
        mfs_error(m, 0x20001, s_only_chapter);
        rc = -1;
    } else {
        *b = *(struct mfs_blk24 *)&m->x98;
        rc = 0;
    }
    pthread_mutex_unlock(&m->mutex);
    return rc;
}

extern const char s_shuffle[] __asm__("s_08296cd8");
extern const char s_repeat[] __asm__("s_08296ce0");

struct mfs_param {
    char pad[4];
    unsigned short off;
    char name[8];
    unsigned char count;
    char values[37];
};

const struct mfs_param *mfs_find_param(const char *name) __asm__("FUN_08046120");
int memcmp(const void *a, const void *b, unsigned n);
unsigned strlen(const char *s);
int strcmp(const char *a, const char *b);
int FUN_0807d780(int h, int v);
int FUN_0807d700(int h, int v);

int mfs_set_param(struct mfs *m, const char *name, const char *value, int len) __asm__("FUN_0804a080");

int mfs_set_param(struct mfs *m, const char *name, const char *value, int len)
{
    int r = 22;
    struct {
        unsigned char v;
    } i;
    const char *v;
    const struct mfs_param *p;

    p = mfs_find_param(name);
    if (p && len && value[len - 1] == 0) {
        v = p->values;
        i.v = 0;
        while (memcmp(value, v, len) != 0 && ++i.v != p->count)
            v += strlen(v) + 1;
        if (i.v != p->count) {
            unsigned short off = p->off;

            pthread_mutex_lock(&m->mutex);
            ((unsigned char *)m)[off] = i.v;
            if (strcmp(name, s_shuffle) == 0)
                r = FUN_0807d780(m->x34, m->x100);
            else if (strcmp(name, s_repeat) == 0)
                r = FUN_0807d700(m->x34, m->x101);
            pthread_mutex_unlock(&m->mutex);
        }
    }
    return mfs_errno(m, r);
}
