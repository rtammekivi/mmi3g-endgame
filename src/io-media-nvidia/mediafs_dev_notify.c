/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c pthread_cond_signal=0x08045024 pthread_cond_broadcast=0x080455dc ChannelCreate=0x080459c0 ChannelDestroy=0x08045900 ConnectAttach=0x08045858 ConnectDetach=0x08045594 ionotify=0x08045978 MsgReceivePulse=0x080458a0 */
struct sigevent {
    int notify;
    int coid;
    void *value;
    short code;
    short priority;
};

struct pulse {
    char p[16];
};

struct mdev {
    int fd;
    int p4;
    int coid;
    int p12[3];
    int running;
    int p28[15];
    void *mutex;
    void *cond;
};

extern const char str_mediafs[] __asm__("s_082a146c");
extern const char msg_no_channel[] __asm__("s_082a1644");
extern const char msg_no_connect[] __asm__("s_082a1670");
extern const char msg_no_pulse[] __asm__("s_082a169c");

int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_signal(void *c);
int pthread_cond_broadcast(void *c);
int ChannelCreate(unsigned flags);
int ChannelDestroy(int chid);
int ConnectAttach(unsigned nd, int pid, int chid, unsigned index, int flags);
int ConnectDetach(int coid);
int ionotify(int fd, int action, int flags, const struct sigevent *ev);
int MsgReceivePulse(int chid, void *pulse, int bytes, void *info);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");

void *mdev_notify_thread(struct mdev *d) __asm__("FUN_0807e2c0");

void *mdev_notify_thread(struct mdev *d)
{
    int chid;
    struct sigevent ev;
    struct pulse pulse;

    pthread_mutex_lock(d->mutex);
    chid = ChannelCreate(0);
    if (chid == -1) {
        io_log(str_mediafs, 2, msg_no_channel);
        return 0;
    }
    d->coid = ConnectAttach(0, 0, chid, 0x40000000, 0);
    if (d->coid == -1) {
        io_log(str_mediafs, 2, msg_no_connect);
        ChannelDestroy(chid);
        pthread_mutex_unlock(d->mutex);
        return 0;
    }
    pthread_cond_broadcast(d->cond);
    ev.notify = 4;
    ev.coid = d->coid;
    ev.priority = -1;
    ev.value = 0;
    ev.code = 0;
    if (ionotify(d->fd, 3, 0x40000000, &ev) == 0) {
        while (d->running) {
            pthread_mutex_unlock(d->mutex);
            if (MsgReceivePulse(chid, &pulse, 16, 0) == -1) {
                io_log(str_mediafs, 2, msg_no_pulse);
                break;
            }
            pthread_mutex_lock(d->mutex);
            pthread_cond_signal(d->cond);
            ev.notify = 4;
            ev.coid = d->coid;
            ev.priority = -1;
            ev.value = 0;
            ev.code = 0;
            if (ionotify(d->fd, 3, 0x40000000, &ev) != 0)
                break;
        }
    }
    ConnectDetach(d->coid);
    d->coid = -1;
    pthread_mutex_unlock(d->mutex);
    ChannelDestroy(chid);
    return 0;
}
