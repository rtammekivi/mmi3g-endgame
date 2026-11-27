/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
struct wms_attr {
    const char *name;
    const char *desc;
    int offset;
    const void *type;
    int flags;
};

struct wms_priv {
    int fd;
    char path[0x800];
    int quit;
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
};

struct wms {
    int type;
    char *name;
    int pad[2];
    struct wms_priv *priv;
    int pad2[2];
};

int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int wms_dcmd(void *fd, int dcmd, void *data, int size) __asm__("FUN_08088b60");

int wms_stop(struct wms *h) __asm__("FUN_08089480");

int wms_stop(struct wms *h)
{
    pthread_mutex_lock(&h->priv->mutex);
    if (h->priv->fd == -1) {
        pthread_mutex_unlock(&h->priv->mutex);
        return 0xfcc;
    }
    if (wms_dcmd(h->priv, 0x4004051f, &h->priv->mode, 4) != 0) {
        pthread_mutex_unlock(&h->priv->mutex);
        return -1;
    }
    if (h->priv->mode == 3) {
        if (wms_dcmd(h->priv, 0x50a, 0, 0) != 0) {
            pthread_mutex_unlock(&h->priv->mutex);
            return -1;
        }
    } else {
        if (wms_dcmd(h->priv, 0x50d, 0, 0) != 0) {
            pthread_mutex_unlock(&h->priv->mutex);
            return -1;
        }
    }
    h->priv->state = 1;
    h->priv->flags = 0x100;
    pthread_mutex_unlock(&h->priv->mutex);
    return 0;
}
