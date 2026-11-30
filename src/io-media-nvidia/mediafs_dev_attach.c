/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strdup=0x080458d0 free=0x08045e64 close=0x08045e10 pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c pthread_cond_wait=0x08045c54 */
struct mdev {
    int fd;
    int fd2;
    int p8;
    char *dev;
    int p10;
    int tid;
    int running;
    int arg;
    unsigned flags;
    char p24[0x30 - 0x24];
    long long t[4];
    unsigned short changed;
    unsigned char shuffle;
    unsigned char repeat;
    char p54[0x58 - 0x54];
    void *mutex;
    void *cond;
    char p60[0x80 - 0x60];
    unsigned pending;
};

extern const char str_mediafs[] __asm__("s_082a146c");
extern const char str_control[] __asm__("s_082a155c");
extern const char str_info_xml[] __asm__("s_082a1570");
extern const char msg_no_url[] __asm__("s_082a15a0");
extern const char msg_no_control[] __asm__("s_082a15b8");
extern const char msg_no_thread[] __asm__("s_082a15dc");
extern const char msg_no_device[] __asm__("s_082a1600");

char *strdup(const char *s);
void free(void *p);
int close(int fd);
int pthread_create(int *tid, void *attr, void *(*fn)(void *), void *arg);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_wait(void *c, void *m);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int mdev_open_path(int *fd, const char *dir, const char *name) __asm__("FUN_0807dce0");
void *mdev_notify_thread(void *d) __asm__("FUN_0807e2c0");
int mdev_probe(const char *path, unsigned *flags) __asm__("FUN_0807db20");
int mdev_get_modes(struct mdev *d) __asm__("FUN_0807d620");
int mdev_get_status(struct mdev *d) __asm__("FUN_0807e760");
int mdev_set_repeat(struct mdev *d, unsigned char v) __asm__("FUN_0807d700");
int mdev_set_shuffle(struct mdev *d, unsigned char v) __asm__("FUN_0807d780");

int mdev_attach(struct mdev *d, const char *path, int arg) __asm__("FUN_0807de00");

int mdev_attach(struct mdev *d, const char *path, int arg)
{
    int r;

    if (d->running)
        return 16;
    d->dev = strdup(path);
    if (d->dev == 0) {
        io_log(str_mediafs, 2, msg_no_url);
        return 12;
    }
    r = mdev_open_path(&d->fd, path, str_control);
    if (r != 0) {
        r = mdev_open_path(&d->fd, path, str_info_xml);
        if (r) {
            io_log(str_mediafs, 2, msg_no_control);
            r = 89;
        } else {
            d->flags |= 1;
            d->running = 1;
        }
    } else {
        pthread_mutex_lock(d->mutex);
        if (pthread_create(&d->tid, 0, mdev_notify_thread, d) != 0) {
            io_log(str_mediafs, 2, msg_no_thread);
            r = 10;
        } else {
            d->flags &= ~1;
            d->running = 1;
            pthread_cond_wait(d->cond, d->mutex);
        }
        pthread_mutex_unlock(d->mutex);
    }
    if (mdev_probe(path, &d->flags) != 0) {
        io_log(str_mediafs, 2, msg_no_device);
        r = 89;
    }
    d->arg = arg;
    {
        long long *t = d->t;

        t[0] = 0;
        t[1] = 0;
        t[2] = 0;
        t[3] = 0;
    }
    if (r == 0) {
        if (d->pending & 1) {
            r = mdev_set_repeat(d, d->repeat);
            d->pending &= ~1;
        }
        if (d->pending & 2) {
            r = mdev_set_shuffle(d, d->shuffle);
            d->pending &= ~2;
        }
        if (r || (r = mdev_get_modes(d)) || (r = mdev_get_status(d)))
            close(d->fd);
    } else
        close(d->fd);
    if (r == 0) {
        d->fd2 = d->fd;
        d->changed |= 123;
    } else {
        free(d->dev);
        d->running = 0;
    }
    return r;
}
