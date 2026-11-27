/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c MsgSendPulse=0x080454c8 pthread_join=0x08045dc8 close=0x08045e10 free=0x08045e64 strdup=0x080458d0 open64=0x0804599c __get_errno_ptr=0x08045684 */
struct mdev {
    int fd;
    int file;
    int coid;
    void *buf;
    char *path;
    int tid;
    unsigned flags;
    int x1c;
    int x20;
    char p24[0x30 - 0x24];
    long long pos;
    char p38[0x50 - 0x38];
    unsigned short changed;
    char p52[0x58 - 0x52];
    void *mutex;
};

extern const char str_mediafs[] __asm__("s_082a146c");
extern const char msg_cant_open[] __asm__("s_082a162c");

int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int MsgSendPulse(int coid, int prio, int code, int value);
int pthread_join(int tid, void **ret);
int close(int fd);
void free(void *p);
char *strdup(const char *s);
int open64(const char *path, int flags, ...);
int *__get_errno_ptr(void);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");

void mdev_stop(struct mdev *d) __asm__("FUN_0807e080");
int mdev_open_file(struct mdev *d, const char *path, long long pos) __asm__("FUN_0807e120");
int mdev_close_file(struct mdev *d) __asm__("FUN_0807e240");

void mdev_stop(struct mdev *d)
{
    if (d->flags & 1) {
        d->flags = 0;
        d->x1c = 0;
        d->x20 = 0;
        pthread_mutex_unlock(d->mutex);
        if (d->coid != -1) {
            MsgSendPulse(d->coid, -1, 0, 0);
            pthread_join(d->tid, 0);
        }
        pthread_mutex_lock(d->mutex);
        close(d->fd);
        free(d->buf);
    }
}

int mdev_open_file(struct mdev *d, const char *path, long long pos)
{
    int r = 0;

    if (d->flags & 1) {
        if (!(d->flags & 2)) {
            if ((d->path = strdup(path)) != 0) {
                if ((d->file = open64(path, 0)) < 0) {
                    r = *__get_errno_ptr();
                    d->file = d->fd;
                    io_log(str_mediafs, 2, msg_cant_open, path, r);
                } else {
                    d->flags |= 0x12;
                    d->pos = pos;
                    d->changed |= 10;
                }
            } else
                r = 12;
        } else
            r = 16;
    } else
        r = 9;
    return r;
}

int mdev_close_file(struct mdev *d)
{
    int r = 0;

    if (d->flags & 2) {
        free(d->path);
        d->path = 0;
        close(d->file);
        d->file = d->fd;
        d->flags &= ~0x12;
        d->pos = 0;
        d->changed |= 10;
    } else
        r = 9;
    return r;
}
