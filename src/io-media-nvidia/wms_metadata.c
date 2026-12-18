/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c calloc=0x08045510 free=0x08045e64 strcmp=0x08045a50 */
struct meta_tags {
    char *keys[255];
    void *values[255];
    unsigned fcc[255];
    int lens[255];
    int flags[255];
    int count;
};

struct wms_dev {
    int fd;
    char pad[0x808 - 4];
    struct { int x[3]; } mutex;
    int fmt;
    char pad2[0x834 - 0x818];
    int size;
    char pad3[0x850 - 0x838];
    void (*notify)(void);
};

struct wms_filter {
    char pad[16];
    struct wms_dev *dev;
};

extern const char s_artist[] __asm__("s_082a2b5c");
extern const char s_title[] __asm__("s_082a2b64");
extern const char s_album[] __asm__("s_082a2b6c");
extern const char s_genre[] __asm__("s_082a2b74");
extern const char s_track[] __asm__("s_082a2b7c");
extern const char s_track_count[] __asm__("s_082a2b84");

int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
void *calloc(unsigned n, unsigned size);
void free(void *p);
int strcmp(const char *a, const char *b);
int wms_dcmd(void *fd, int dcmd, void *data, int size) __asm__("FUN_08088b60");
void meta_tag_add_text(struct meta_tags *t, const char *key, const char *value) __asm__("FUN_08088be0");
void meta_tag_add_int(struct meta_tags *t, const char *key, int value) __asm__("FUN_08088c80");

void a2dp_flush_request(void *c, int reason);
void a2dp_play_request(void);
void a2dp_status_wake(void);
int wms_cmd_510(struct wms_filter *f) __asm__("FUN_080895a0");
int wms_cmd_511(struct wms_filter *f) __asm__("FUN_08089660");
int wms_cmd_50d(struct wms_filter *f) __asm__("FUN_08089720");
int wms_meta_read(struct wms_filter *f, struct meta_tags **out) __asm__("FUN_080897e0");
void wms_meta_free(struct meta_tags *t) __asm__("FUN_08089940");
int wms_meta_find(struct meta_tags *t, const char *key, int n, void **value, unsigned *fcc, int *len) __asm__("FUN_080899e0");
int wms_meta_next(struct meta_tags *t, int *iter, char **key, void **value, unsigned *fcc, int *len) __asm__("FUN_08089aa0");
int wms_format_next(void *f, int *fmt, int *iter) __asm__("FUN_08089b20");
void wms_set_notify(struct wms_filter *f, void (*notify)(void)) __asm__("FUN_08089b60");
int wms_nop(void *f) __asm__("FUN_08089b80");

int wms_cmd_510(struct wms_filter *f)
{
    pthread_mutex_lock(&f->dev->mutex);
    if (f->dev->fd == -1) {
        pthread_mutex_unlock(&f->dev->mutex);
        return 0xfcc;
    }
    if (wms_dcmd(f->dev, 0x510, 0, 0) != 0) {
        pthread_mutex_unlock(&f->dev->mutex);
        return -1;
    }
    f->dev->fmt = 4;
    f->dev->size = 0x200;
    pthread_mutex_unlock(&f->dev->mutex);
    a2dp_flush_request(0, 4);
    return 0;
}

int wms_cmd_511(struct wms_filter *f)
{
    pthread_mutex_lock(&f->dev->mutex);
    if (f->dev->fd == -1) {
        pthread_mutex_unlock(&f->dev->mutex);
        return 0xfcc;
    }
    if (wms_dcmd(f->dev, 0x511, 0, 0) != 0) {
        pthread_mutex_unlock(&f->dev->mutex);
        return -1;
    }
    f->dev->fmt = 4;
    f->dev->size = 0x400;
    pthread_mutex_unlock(&f->dev->mutex);
    a2dp_flush_request(0, 5);
    return 0;
}

int wms_cmd_50d(struct wms_filter *f)
{
    int scanning;

    pthread_mutex_lock(&f->dev->mutex);
    if (f->dev->fd == -1) {
        pthread_mutex_unlock(&f->dev->mutex);
        return 0xfcc;
    }
    if (wms_dcmd(f->dev, 0x50d, 0, 0) != 0) {
        pthread_mutex_unlock(&f->dev->mutex);
        return -1;
    }
    scanning = f->dev->fmt == 4;
    f->dev->fmt = 1;
    f->dev->size = 0x100;
    pthread_mutex_unlock(&f->dev->mutex);
    a2dp_play_request();
    if (scanning)
        a2dp_flush_request(0, 6);
    else
        a2dp_status_wake();
    return 0;
}

int wms_meta_read(struct wms_filter *f, struct meta_tags **out)
{
    char buf[256];
    int track;
    int count;

    count = 0;
    track = 0;
    *out = calloc(1, sizeof(struct meta_tags));
    if (*out == 0)
        return 0xfcc;
    (*out)->count = 0;
    if (wms_dcmd(f->dev, 0x40010565, buf, 0xff) == 0)
        meta_tag_add_text(*out, s_artist, buf);
    if (wms_dcmd(f->dev, 0x40010564, buf, 0xff) == 0)
        meta_tag_add_text(*out, s_title, buf);
    if (wms_dcmd(f->dev, 0x40010566, buf, 0xff) == 0)
        meta_tag_add_text(*out, s_album, buf);
    if (wms_dcmd(f->dev, 0x40010567, buf, 0xff) == 0)
        meta_tag_add_text(*out, s_genre, buf);
    if (wms_dcmd(f->dev, 0x40040568, &track, 4) == 0)
        meta_tag_add_int(*out, s_track, track);
    if (wms_dcmd(f->dev, 0x40040569, &count, 4) == 0)
        meta_tag_add_int(*out, s_track_count, count);
    return 0;
}

void wms_meta_free(struct meta_tags *t)
{
    int i;

    if (t) {
        if (t->count) {
            for (i = 0; i < t->count; i++) {
                if (t->keys[i])
                    free(t->keys[i]);
                if (t->flags[i] && t->values[i])
                    free(t->values[i]);
            }
        }
        free(t);
    }
}

int wms_meta_find(struct meta_tags *t, const char *key, int n, void **value, unsigned *fcc, int *len)
{
    int i;

    for (i = 0; i < t->count; i++) {
        if (strcmp(key, t->keys[i]) == 0) {
            if (n == 0) {
                *value = t->values[i];
                *fcc = t->fcc[i];
                *len = t->lens[i];
                return 1;
            }
            n--;
        }
    }
    return 0;
}

int wms_meta_next(struct meta_tags *t, int *iter, char **key, void **value, unsigned *fcc, int *len)
{
    if (*iter >= t->count)
        return 0;
    *key = t->keys[*iter];
    *value = t->values[*iter];
    *fcc = t->fcc[*iter];
    *len = t->lens[*iter];
    (*iter)++;
    return 1;
}

int wms_format_next(void *f, int *fmt, int *iter)
{
    if (*iter == 0) {
        *fmt = 4;
        (*iter)++;
        return 0;
    }
    return -1;
}

void wms_set_notify(struct wms_filter *f, void (*notify)(void))
{
    f->dev->notify = notify;
}

int wms_nop(void *f)
{
    return 0;
}
