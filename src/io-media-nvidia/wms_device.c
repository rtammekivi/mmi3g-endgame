/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: calloc=0x08045510 sprintf=0x08045aec strdup=0x080458d0 pthread_mutex_init=0x08045d14 free=0x08045e64 pthread_join=0x08045dc8 pthread_mutex_destroy=0x08045c3c close=0x08045e10 pthread_mutex_lock=0x08045c48 open=0x08045d38 __get_errno_ptr=0x08045684 AoLog=0x080453f0 pthread_mutex_unlock=0x08045a5c pthread_create=0x08045090 */
struct wms_attr {
    const char *name;
    const char *desc;
    int offset;
    const void *type;
    int flags;
};

struct wms_attrs {
    struct wms_attr a[16];
};

struct wms_priv {
    int fd;
    char path[0x800];
    volatile int quit;
    struct { int x[2]; } mutex;
    int tid;
    int state;
    int connected;
    int mode;
    int pad820[2];
    int info[3];
    int flags;
    int attr838;
    int attr83c;
    char pad840[0x868 - 0x840];
    struct wms_attr *attrs;
    int pad86c;
    int pos;
    int dur;
    long pause_due;
    long base;
    int chid;
    int coid;
};

struct wms {
    int type;
    char *name;
    int pad[2];
    struct wms_priv *priv;
    int pad2[2];
};

extern int wms_count __asm__("d_082c47d0");
extern const struct wms_attrs wms_attr_template __asm__("d_082a27a0");
extern const char fmt_name[] __asm__("s_082a2ad0");
extern const char msg_open_failed[] __asm__("s_082a2ae0");
extern const char msg_opened[] __asm__("s_082a2b0c");
extern const char msg_thread_failed[] __asm__("s_082a2b24");

typedef unsigned int size_t;
void *calloc(size_t n, size_t size);
int sprintf(char *buf, const char *fmt, ...);
char *strdup(const char *s);
void free(void *p);
int pthread_mutex_init(void *m, void *attr);
int pthread_mutex_destroy(void *m);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_join(int tid, void **ret);
int pthread_create(int *tid, void *attr, void *(*fn)(void *), void *arg);
int open(const char *path, int flags, ...);
int close(int fd);
int *__get_errno_ptr(void);
void AoLog(int level, const char *fmt, ...);
int ChannelCreate(unsigned flags);
int ChannelDestroy(int chid);
int ConnectAttach(unsigned nd, int pid, int chid, unsigned index, int flags);
int ConnectDetach(int coid);
int MsgSendPulse(int coid, int priority, int code, int value);
int wms_dcmd(void *fd, int dcmd, void *data, int size) __asm__("FUN_08088b60");
void *wms_poller(void *arg) __asm__("FUN_0808a020");
void a2dp_flush_request(void *c, int reason);
void a2dp_status_wake(void);
void iom_dbg_line(const char *line, int len);
void wms_media_set(struct wms *h, int media);

struct wms *wms_create(void) __asm__("FUN_08088ee0");
int wms_destroy(struct wms *h) __asm__("FUN_08089040");
int wms_open(struct wms *h) __asm__("FUN_080890e0");
int wms_play(struct wms *h) __asm__("FUN_080892c0");
int wms_pause(struct wms *h) __asm__("FUN_080893a0");

struct wms *wms_create(void)
{
    struct wms *h;
    struct wms_attr *a;
    char buf[20];

    h = calloc(1, sizeof *h);
    if (!h)
        return 0;
    sprintf(buf, fmt_name, ++wms_count);
    h->name = strdup(buf);
    if (!h->name)
        return (struct wms *)wms_destroy(h);
    h->type = 2;
    h->priv = calloc(1, sizeof *h->priv);
    if (!h->priv)
        goto fail;
    if (!(h->priv->attrs = calloc(1, sizeof(struct wms_attrs))))
        goto fail;
    *(struct wms_attrs *)h->priv->attrs = wms_attr_template;
    for (a = h->priv->attrs; a->name; a++)
        a->offset = (int)h->priv + a->offset;
    h->priv->fd = -1;
    h->priv->chid = -1;
    h->priv->coid = -1;
    h->priv->attr838 = 0;
    h->priv->attr83c = 0;
    h->priv->flags = 16;
    if (pthread_mutex_init(&h->priv->mutex, 0) == 0)
        return h;
fail:
    wms_destroy(h);
    return 0;
}

int wms_destroy(struct wms *h)
{
    if (!h)
        return -1;
    if (h->priv) {
        if (h->priv->fd != -1) {
            h->priv->quit = 1;
            if (h->priv->coid != -1)
                MsgSendPulse(h->priv->coid, -1, 2, 0);
            pthread_join(h->priv->tid, 0);
            if (h->priv->coid != -1) {
                ConnectDetach(h->priv->coid);
                h->priv->coid = -1;
            }
            if (h->priv->chid != -1) {
                ChannelDestroy(h->priv->chid);
                h->priv->chid = -1;
            }
            pthread_mutex_destroy(&h->priv->mutex);
            close(h->priv->fd);
            h->priv->fd = -1;
        }
        if (h->priv->attrs)
            free(h->priv->attrs);
        free(h->priv);
    }
    if (h->name)
        free(h->name);
    free(h);
    return 0;
}

int wms_open(struct wms *h)
{
    int fd;
    int err;
    int mode;
    char line[80];

    pthread_mutex_lock(&h->priv->mutex);
    fd = h->priv->fd;
    if (fd == -1) {
        if ((h->priv->fd = open(h->priv->path, 0)) == -1) {
            err = *__get_errno_ptr();
            AoLog(2, msg_open_failed, h->priv->path, err);
            iom_dbg_line(line, sprintf(line, "player open: open failed errno=%d\n", err));
            pthread_mutex_unlock(&h->priv->mutex);
            return 2;
        }
        AoLog(2, msg_opened, h->priv->path);
        h->priv->chid = ChannelCreate(0);
        if (h->priv->chid == -1) {
            err = *__get_errno_ptr();
            AoLog(2, msg_thread_failed, err);
            iom_dbg_line(line, sprintf(line, "player open: ChannelCreate failed errno=%d\n", err));
            close(h->priv->fd);
            h->priv->fd = fd;
            pthread_mutex_unlock(&h->priv->mutex);
            return err;
        }
        h->priv->coid = ConnectAttach(0, 0, h->priv->chid, 0x40000000, 0);
        if (h->priv->coid == -1) {
            err = *__get_errno_ptr();
            AoLog(2, msg_thread_failed, err);
            iom_dbg_line(line, sprintf(line, "player open: ConnectAttach failed errno=%d\n", err));
            ChannelDestroy(h->priv->chid);
            h->priv->chid = -1;
            close(h->priv->fd);
            h->priv->fd = fd;
            pthread_mutex_unlock(&h->priv->mutex);
            return err;
        }
        h->priv->quit = 0;
        err = pthread_create(&h->priv->tid, 0, wms_poller, h);
        if (err) {
            AoLog(2, msg_thread_failed, err);
            iom_dbg_line(line, sprintf(line, "player open: pthread_create failed err=%d\n", err));
            ConnectDetach(h->priv->coid);
            h->priv->coid = -1;
            ChannelDestroy(h->priv->chid);
            h->priv->chid = -1;
            close(h->priv->fd);
            h->priv->fd = fd;
            pthread_mutex_unlock(&h->priv->mutex);
            return err;
        }
    }
    if ((err = wms_dcmd(h->priv, 0x4004051e, &h->priv->connected, 4)) == 0
        && (err = wms_dcmd(h->priv, 0x400c0520, h->priv->info, 12)) == 0) {
        if (wms_dcmd(h->priv, 0x4004051f, &mode, 4) != 0)
            mode = 0;
        wms_media_set(h, mode);
        h->priv->state = 3;
        h->priv->flags = 64;
        pthread_mutex_unlock(&h->priv->mutex);
        return 0;
    }
    pthread_mutex_unlock(&h->priv->mutex);
    return err;
}

int wms_play(struct wms *h)
{
    int err;
    char line[64];

    pthread_mutex_lock(&h->priv->mutex);
    if (h->priv->fd == -1) {
        pthread_mutex_unlock(&h->priv->mutex);
        return 0xfcc;
    }
    if (h->priv->connected == 1) {
        err = wms_dcmd(h->priv, 0x514, 0, 0);
        if (err)
            iom_dbg_line(line, sprintf(line, "player stop: device does not answer, stopped anyway\n"));
    }
    h->priv->state = 3;
    h->priv->flags = 16;
    pthread_mutex_unlock(&h->priv->mutex);
    a2dp_status_wake();
    return 0;
}

int wms_pause(struct wms *h)
{
    char line[64];

    pthread_mutex_lock(&h->priv->mutex);
    if (h->priv->fd == -1) {
        pthread_mutex_unlock(&h->priv->mutex);
        return 0xfcc;
    }
    if (h->priv->connected == 1 && wms_dcmd(h->priv, 0x50c, 0, 0))
        iom_dbg_line(line, sprintf(line, "player pause: device does not answer, paused anyway\n"));
    h->priv->state = 2;
    h->priv->flags = 64;
    pthread_mutex_unlock(&h->priv->mutex);
    a2dp_flush_request(0, 9);
    return 0;
}
