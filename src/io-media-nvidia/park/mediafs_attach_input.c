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

struct mfs_class *mfs_class_create(struct mfs_dll *dll) __asm__("FUN_08046fc0");
void mfs_class_destroy(struct mfs_class *c) __asm__("FUN_080470c0");

struct mfs_class *mfs_class_create(struct mfs_dll *dll)
{
    struct mfs_class *c;
    const char *s;
    char *end;
    long v;

    c = malloc(sizeof *c);
    if (c) {
        s = config_get(dll->config, s_prio);
        if (s == 0 || (v = strtol(s, &end, 0)) <= 0 || v > 0x7fff || *end != 0) {
            mfs_log(s_2wire, 2, s_missing, s_prio);
        } else {
            c->prio = v;
            c->b = 0;
            c->a = 0;
            if (pthread_mutex_init(&c->mutex, 0) == 0)
                return c;
            mfs_log(s_2wire, 2, s_no_mutex);
        }
    } else
        mfs_log(s_2wire, 2, s_no_class);
    return 0;
}

void mfs_class_destroy(struct mfs_class *c)
{
    if (c->b)
        mfs_log(s_2wire, 2, s_cleanup);
    pthread_mutex_destroy(&c->mutex);
    free(c);
}

struct pthread_attr {
    char x[76];
};

struct sched_param {
    int sched_priority;
    int sched_curpriority;
    int reserved[8];
};

int pthread_cond_init(struct pthread_cond *c, const void *attr);
int pthread_cond_destroy(struct pthread_cond *c);
int pthread_cond_signal(struct pthread_cond *c);
int pthread_mutex_lock(struct pthread_mutex *m);
int pthread_mutex_unlock(struct pthread_mutex *m);
int pthread_attr_init(struct pthread_attr *a);
int pthread_attr_destroy(struct pthread_attr *a);
int pthread_attr_setinheritsched(struct pthread_attr *a, int v);
int pthread_attr_setschedpolicy(struct pthread_attr *a, int v);
int pthread_attr_setschedparam(struct pthread_attr *a, const struct sched_param *p);
int pthread_create(int *tid, const struct pthread_attr *a, void *(*fn)(void *), void *arg);
int pthread_join(int tid, void **ret);
void *calloc(unsigned n, unsigned size);
int snd_pcm_plugin_flush(int h, int ch);
int snd_mixer_close(int h);
int snd_pcm_close(int h);

void *mfs_status_thread(void *arg) __asm__("FUN_08046920");
int mfs_resume(struct mfs *m) __asm__("FUN_080466a0");
int FUN_0807dbe0(struct pthread_mutex *m, struct pthread_cond *c, void *t);
void FUN_0807d800(int h, struct mfs_info *info, int n);
int FUN_0807eca0(int);
void FUN_0807e240(int);
void FUN_0807e080(int);
void FUN_0807dc80(int);
int FUN_0807b580(int h, int cmd, void *buf, int len);

struct mfs *mfs_create(struct mfs_class *c, int h, int x4) __asm__("FUN_08047120");
void mfs_destroy(struct mfs *m) __asm__("FUN_08047300");

struct mfs *mfs_create(struct mfs_class *c, int h, int x4)
{
    struct mfs *m;
    struct pthread_attr attr;
    struct sched_param param;
    int i;

    m = calloc(1, sizeof *m);
    if (m) {
        m->h = h;
        m->cls = c;
        m->x4 = x4;
        m->sub.vol = 50;
        m->sub.bal = 50;
        m->sub.count = 1000;
        m->state = 0;
        m->flags = 4;
        m->sub.x24 = 1;
        m->x9c = 1;
        for (i = 0; i < 6; i++) {
            m->ptra[i] = m->bufa[i];
            m->ptrb[i] = m->bufb[i];
        }
        if (pthread_mutex_init(&m->mutex, 0) == 0) {
            if (pthread_cond_init(&m->cond, 0) == 0) {
                param.sched_priority = c->prio;
                pthread_attr_init(&attr);
                pthread_attr_setinheritsched(&attr, 2);
                pthread_attr_setschedpolicy(&attr, 1);
                pthread_attr_setschedparam(&attr, &param);
                if (pthread_create(&m->tid, &attr, mfs_status_thread, m) == 0) {
                    pthread_attr_destroy(&attr);
                    if ((m->x34 = FUN_0807dbe0(&m->mutex, &m->cond, m->xf8)) != 0) {
                        pthread_mutex_lock(&c->mutex);
                        m->id = ++c->a;
                        c->b++;
                        pthread_mutex_unlock(&c->mutex);
                        return m;
                    }
                } else
                    pthread_attr_destroy(&attr);
                pthread_cond_destroy(&m->cond);
            }
            pthread_mutex_destroy(&m->mutex);
        }
        free(m);
    }
    return 0;
}

void mfs_destroy(struct mfs *m)
{
    struct mfs_class *c;

    pthread_mutex_lock(&m->mutex);
    FUN_0807d800(m->x34, &m->info, 1);
    if (m->info.flags & 2) {
        if (m->state == 4) {
            FUN_0807eca0(m->x34);
            m->state = 1;
            FUN_0807b580(m->h, 4, &m->xb0, 24);
        }
        FUN_0807e240(m->x34);
    }
    if (m->pcm) {
        mfs_resume(m);
        snd_pcm_plugin_flush(m->pcm, 0);
        snd_mixer_close(m->mixer);
        snd_pcm_close(m->pcm);
    }
    m->h = 0;
    pthread_cond_signal(&m->cond);
    pthread_mutex_unlock(&m->mutex);
    pthread_join(m->tid, 0);
    pthread_mutex_lock(&m->mutex);
    FUN_0807e080(m->x34);
    pthread_mutex_unlock(&m->mutex);
    FUN_0807dc80(m->x34);
    pthread_cond_destroy(&m->cond);
    pthread_mutex_destroy(&m->mutex);
    c = m->cls;
    free(m);
    pthread_mutex_lock(&c->mutex);
    c->b--;
    pthread_mutex_unlock(&c->mutex);
}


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

int mfs_set_device(struct mfs *m, const char *dev)
{
    int r;

    if ((r = pthread_mutex_lock(&m->mutex)) == 0) {
        if ((r = FUN_0807de00(m->x34, dev, m->sub.count)) == 0) {
            mfs_poll(m, 0x60);
            m->state = 1;
            m->flags &= ~0x10;
            if (mfs_signal(m, s_set_device) == -1) {
                pthread_mutex_unlock(&m->mutex);
                return -1;
            }
        }
        pthread_mutex_unlock(&m->mutex);
    }
    return mfs_errno(m, r);
}

int mfs_set_mixer(struct mfs *m, const char *name)
{
    struct mfs_group saved;
    int r;

    if (mfs_lock(m) == 0) {
        if (strncmp(m->group.name, name, 32) != 0
            && (m->pcm != 0 || (*name != 0 && (r = mfs_audio_open(m)) == 0))) {
            saved = m->group;
            mfs_resume(m);
            strncpy(m->group.name, name, 32);
            if (*name != 0) {
                if ((r = mfs_start(m, m->sub.xcb != 0 || m->state != 4)) != 0) {
                    m->group = saved;
                    mfs_autostart(m);
                    mfs_error(m, 1, s_apply_failed, r);
                }
            } else
                mfs_error(m, 0x20001, s_empty);
        } else
            mfs_error(m, 1, s_mixer_problem);
        pthread_mutex_unlock(&m->mutex);
    }
    return -1;
}


void *memcpy(void *d, const void *s, unsigned n);

int mfs_set_volume(struct mfs *m, int idx, const void *val) __asm__("FUN_080478a0");
int mfs_get_volume(struct mfs *m, int idx, void *val) __asm__("FUN_080479a0");

int mfs_set_volume(struct mfs *m, int idx, const void *val)
{
    int rc;

    if (mfs_lock(m) != 0)
        return -1;
    if (idx != 0 || !(m->flags & 2)) {
        mfs_error(m, 0x20001, s_invalid);
        rc = -1;
    } else {
        memcpy(&m->sub.vol, val, 4);
        if (m->group.name[0] == 0)
            rc = 0;
        else if ((rc = mfs_start(m, m->sub.xcb)) != 0) {
            mfs_error(m, 1, s_apply_volume);
            rc = -1;
        }
    }
    pthread_mutex_unlock(&m->mutex);
    return rc;
}

int mfs_get_volume(struct mfs *m, int idx, void *val)
{
    int rc;

    if (mfs_lock(m) != 0)
        return -1;
    if (idx != 0 || !(m->flags & 2)) {
        mfs_error(m, 0x20001, s_invalid);
        rc = -1;
    } else {
        memcpy(val, &m->sub.vol, 4);
        rc = 0;
    }
    pthread_mutex_unlock(&m->mutex);
    return rc;
}


int FUN_0807e840(int h, int timeout);
int FUN_0807db00(int h, char **bufs);
int mfs_check(struct mfs *m) __asm__("FUN_08046300");
void mfs_update_size(struct mfs *m) __asm__("FUN_080467e0");

int mfs_play(struct mfs *m) __asm__("FUN_08047a80");

static inline int mfs_seeking(struct mfs *m)
{
    int r;

    if (m->flags & 0x20)
        r = -1;
    else
        r = 0;
    return r;
}

int mfs_play(struct mfs *m)
{
    int r = 0;

    if (mfs_lock(m) != 0)
        return -1;
    if (mfs_seeking(m) != 0) {
        pthread_mutex_unlock(&m->mutex);
        return -1;
    }
    if (m->state == 1) {
        if (m->sub.count == 0) {
            m->state = 2;
            FUN_0807b580(m->h, 4, &m->xb0, 24);
        } else if ((r = FUN_0807e840(m->x34, m->sub.count)) == 0) {
            m->state = 4;
            m->flags |= 0x40;
            if (mfs_poll(m, 0xffff) & 8)
                FUN_0807b580(m->h, 4, &m->xb0, 24);
            mfs_autostart(m);
            if (mfs_signal(m, s_play) == -1) {
                pthread_mutex_unlock(&m->mutex);
                return -1;
            }
            if ((m->flags & 8) && FUN_0807db00(m->x34, m->ptra) != 0) {
                m->flags |= 0x10;
                FUN_0807b580(m->h, 14, &m->st.size, 8);
            }
            mfs_update_size(m);
        }
        if (r == 0)
            r = mfs_check(m);
    }
    pthread_mutex_unlock(&m->mutex);
    return mfs_errno(m, r);
}

int mfs_pause(struct mfs *m) __asm__("FUN_08047e20");

int mfs_pause(struct mfs *m)
{
    int r;

    if (mfs_lock(m) != 0)
        return -1;
    if (mfs_seeking(m) != 0) {
        pthread_mutex_unlock(&m->mutex);
        return -1;
    }
    mfs_poll(m, 0xffff);
    if ((r = FUN_0807eca0(m->x34)) == 0) {
        m->flags &= ~0x40;
        if (mfs_poll(m, 0xffff) & 8)
            FUN_0807b580(m->h, 4, &m->xb0, 24);
        else if (m->state == 2) {
            m->state = 1;
            FUN_0807b580(m->h, 4, &m->xb0, 24);
        }
    }
    pthread_mutex_unlock(&m->mutex);
    return mfs_errno(m, r);
}

extern const char s_not_playing[] __asm__("s_08296a4c");

int FUN_0807eb40(int h, int what, int *val);

int mfs_get_info(struct mfs *m, int what, int val) __asm__("FUN_08048120");

int mfs_get_info(struct mfs *m, int what, int val)
{
    int r;

    if (mfs_lock(m) != 0)
        return -1;
    if (m->state <= 1)
        mfs_error(m, 0x20002, s_not_playing);
    else {
        r = FUN_0807eb40(m->x34, what, &val);
        if (r == 0)
            goto done;
        mfs_errno(m, r);
    }
    pthread_mutex_unlock(&m->mutex);
    return -1;
done:
    pthread_mutex_unlock(&m->mutex);
    return val;
}

extern const char s_restore[] __asm__("s_08296a70");

int FUN_0807eba0(int h, int a, int b);

int mfs_restore_state(struct mfs *m, int a, int b) __asm__("FUN_08048380");

int mfs_restore_state(struct mfs *m, int a, int b)
{
    int r;

    if (mfs_lock(m) != 0)
        return -1;
    if (mfs_seeking(m) != 0) {
        pthread_mutex_unlock(&m->mutex);
        return -1;
    }
    if ((r = FUN_0807eba0(m->x34, a, b)) == 0) {
        m->flags |= 0x40;
        mfs_poll(m, 0xffff);
        FUN_0807b580(m->h, 4, &m->xb0, 24);
        if (mfs_signal(m, s_restore) == -1) {
            pthread_mutex_unlock(&m->mutex);
            return -1;
        }
        if ((*(unsigned *)&m->flags & 0x18) == 8 && FUN_0807db00(m->x34, m->ptra) != 0) {
            m->flags |= 0x10;
            FUN_0807b580(m->h, 14, &m->st.size, 8);
        }
    }
    pthread_mutex_unlock(&m->mutex);
    return mfs_errno(m, r);
}

extern const char s_not_playing2[] __asm__("s_08296a8c");

int mfs_get_status(struct mfs *m, struct mfs_stat *out) __asm__("FUN_080486c0");

int mfs_get_status(struct mfs *m, struct mfs_stat *out)
{
    int r;

    if (mfs_lock(m) != 0)
        return -1;
    if (mfs_seeking(m) != 0) {
        pthread_mutex_unlock(&m->mutex);
        return -1;
    }
    r = 0;
    if (m->state == 0) {
        mfs_error(m, 0x20002, s_not_playing2);
        r = -1;
    } else {
        if (m->state != 4 || (r = FUN_0807e760(m->x34)) == 0) {
            mfs_poll(m, 0xffff);
            *out = m->st;
        }
        r = mfs_errno(m, r);
    }
    pthread_mutex_unlock(&m->mutex);
    return r;
}

extern const char s_set_speed[] __asm__("s_08296aa4");

struct mfs_pstate {
    int x[6];
};

int mfs_get_state(struct mfs *m, struct mfs_pstate *out) __asm__("FUN_080489c0");
int mfs_set_speed(struct mfs *m, int speed) __asm__("FUN_08048a80");

int mfs_get_state(struct mfs *m, struct mfs_pstate *out)
{
    int rc;

    if (mfs_lock(m) == 0) {
        *out = *(struct mfs_pstate *)&m->xb0;
        pthread_mutex_unlock(&m->mutex);
        rc = 0;
    } else
        rc = -1;
    return rc;
}

int mfs_set_speed(struct mfs *m, int speed)
{
    int r;

    if (mfs_lock(m) != 0)
        return -1;
    if (mfs_seeking(m) != 0) {
        pthread_mutex_unlock(&m->mutex);
        return -1;
    }
    r = 0;
    if (speed != m->sub.count) {
        if (m->state <= 1)
            m->sub.count = speed;
        else if ((r = FUN_0807e840(m->x34, speed)) == 0) {
            m->flags |= 0x40;
            mfs_poll(m, 0xffff);
            FUN_0807b580(m->h, 4, &m->xb0, 24);
            if (mfs_signal(m, s_set_speed) == -1) {
                pthread_mutex_unlock(&m->mutex);
                return -1;
            }
            if ((*(unsigned *)&m->flags & 0x18) == 8 && FUN_0807db00(m->x34, m->ptra) != 0) {
                m->flags |= 0x10;
                FUN_0807b580(m->h, 14, &m->st.size, 8);
            }
        }
    }
    pthread_mutex_unlock(&m->mutex);
    return mfs_errno(m, r);
}

extern const char s_send_command[] __asm__("s_08296ac4");

int FUN_0807d840(int h, int cmd);

int mfs_send_command(struct mfs *m, int cmd) __asm__("FUN_08048de0");

int mfs_send_command(struct mfs *m, int cmd)
{
    int r;

    if (mfs_lock(m) != 0)
        return -1;
    if (mfs_seeking(m) != 0) {
        pthread_mutex_unlock(&m->mutex);
        return -1;
    }
    r = FUN_0807d840(m->x34, cmd);
    if (mfs_signal(m, s_send_command) == -1) {
        pthread_mutex_unlock(&m->mutex);
        return -1;
    }
    pthread_mutex_unlock(&m->mutex);
    return mfs_errno(m, r);
}

extern const char s_set_notify[] __asm__("s_08296ae0");
extern const char s_no_seek[] __asm__("s_08296b04");

int mfs_set_time_notify(struct mfs *m, int v) __asm__("FUN_080490a0");
int mfs_get_time_notify(struct mfs *m, int *v) __asm__("FUN_08049180");
int mfs_seek_time(struct mfs *m) __asm__("FUN_08049200");

int mfs_set_time_notify(struct mfs *m, int v)
{
    if (mfs_lock(m) == 0) {
        m->notify = v;
        if (mfs_signal(m, s_set_notify) != -1) {
            pthread_mutex_unlock(&m->mutex);
            return 0;
        }
        pthread_mutex_unlock(&m->mutex);
    }
    return -1;
}

int mfs_get_time_notify(struct mfs *m, int *v)
{
    int rc;

    if (mfs_lock(m) == 0) {
        *v = m->notify;
        pthread_mutex_unlock(&m->mutex);
        rc = 0;
    } else
        rc = -1;
    return rc;
}

int mfs_seek_time(struct mfs *m)
{
    mfs_error(m, 0x10003, s_no_seek);
    return -1;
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

static inline int mfs_arm(struct mfs *m, const char *who)
{
    int rc;

    if ((rc = mfs_tick(m)) == -1)
        return rc;
    return mfs_signal(m, who);
}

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
        if (mfs_tick(m) == -1 || mfs_signal(m, s_attach) == -1) {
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
        m->st.id = 0;
        m->xb0 = 0;
        rc = 0;
        FUN_0807e240(m->x34);
        mfs_poll(m, 0xffff);
    }
    pthread_mutex_unlock(&m->mutex);
    return rc;
}
