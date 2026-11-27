/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoLog=0x080453f0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
struct wms_event {
    int type;
    int value;
};

struct wms_dev {
    int fd;
    char pad[0x808 - 4];
    struct { int x[0x844 - 0x808 >> 2]; } mutex;
    int last;
    char pad2[0x850 - 0x848];
    void (*notify)(void);
};

struct wms_filter {
    char pad[16];
    struct wms_dev *dev;
};

extern const char msg_thread_exit[] __asm__("s_082a2a94");

void AoLog(int level, const char *fmt, ...);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int wms_dcmd(void *fd, int dcmd, void *data, int size) __asm__("FUN_08088b60");

int wms_wait_event(struct wms_filter *f, struct wms_event *ev) __asm__("FUN_08088d20");

int wms_wait_event(struct wms_filter *f, struct wms_event *ev)
{
    int ok;

    pthread_mutex_lock(&f->dev->mutex);
    ok = wms_dcmd(f->dev, 0x80080578, &ev, 8) == 0;
    if (ok) {
        f->dev->last = ev->value;
        pthread_mutex_unlock(&f->dev->mutex);
        return ok;
    }
    AoLog(2, msg_thread_exit);
    pthread_mutex_unlock(&f->dev->mutex);
    return ok;
}
