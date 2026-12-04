/* asmtree-cflags: -gcc=2.95 -O2 -fno-rerun-cse-after-loop */
/* asmtree-syms: strncmp=0x0804572c strnicmp=0x08045b70 strlen=0x08045d20 strcpy=0x08044fb8 strchr=0x08045d50 strcmp=0x08045a50 strrchr=0x080454f8 strtol=0x080454bc strcat=0x080455a0 open=0x08045d38 fcntl=0x08045db0 pthread_mutex_init=0x08045d14 malloc=0x08045300 AoLog=0x080453f0 strdup=0x080458d0 getpid=0x08045210 ConnectServerInfo=0x08045aa4 calloc=0x08045510 free=0x08045e64 close=0x08045e10 pthread_mutex_destroy=0x08045c3c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
struct cd_track {
    unsigned start;
    unsigned end;
    int idx;
    int flags;
    long long dur;
};

struct cd_attr {
    const char *name;
    const char *desc;
    int off;
    const void *range;
    unsigned flags;
};

struct cd_attrs {
    struct cd_attr a[10];
};

struct cd_dev {
    int fd;
    char pad[0x370 - 4];
    unsigned start;
    int mutex[2];
    char *path;
    struct cd_track *tracks;
    int first;
    int pad388;
    int ntracks;
    int cur;
    int f394;
    int f398;
    int f39c;
    int f3a0;
    short local;
    short dts;
    int f3a8;
    char pad3ac[0x3b8 - 0x3ac];
    const char *err;
    struct cd_attr *attrs;
};

struct cd_obj {
    char *name;
    const void *ops;
    int pad;
    struct cd_dev *dev;
};

struct server_info {
    unsigned nd;
    int pad[11];
};

extern const char str_rb[] __asm__("d_082a3288");
extern const char str_cdda[] __asm__("s_082a328c");
extern const char str_dts_no[] __asm__("s_082a3294");
extern const char str_dts_yes[] __asm__("s_082a329c");
extern const char str_info[] __asm__("s_082a32a4");
extern const char str_err[] __asm__("s_082a32b4");
extern const char str_bad_track[] __asm__("s_082a32c8");
extern const char str_nomem[] __asm__("s_082a3308");
extern const struct cd_attrs cd_attr_tmpl __asm__("d_082a2fdc");
extern const char cd_ops[] __asm__("d_082c48e8");

int strncmp(const char *a, const char *b, unsigned n);
int strnicmp(const char *a, const char *b, unsigned n);
unsigned strlen(const char *s);
char *strcpy(char *d, const char *s);
char *strchr(const char *s, int c);
int strcmp(const char *a, const char *b);
char *strrchr(const char *s, int c);
long strtol(const char *s, char **e, int base);
char *strcat(char *d, const char *s);
int open(const char *path, int flags, ...);
int fcntl(int fd, int cmd, ...);
int pthread_mutex_init(void *m, void *a);
void *malloc(unsigned n);
void AoLog(int level, const char *fmt, ...);
char *strdup(const char *s);
int getpid(void);
int ConnectServerInfo(int pid, int coid, struct server_info *info);
void *calloc(unsigned n, unsigned size);
void free(void *p);
int close(int fd);
int pthread_mutex_destroy(void *m);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
const char *FUN_0808ab60(struct cd_dev *d) __asm__("FUN_0808ab60");
int FUN_0808ac40(struct cd_obj *o) __asm__("FUN_0808ac40");

struct cd_obj *FUN_0808ace0(const char *path, const char *mode)
{
    struct server_info info;
    int track;
    int dts;
    char *buf;
    char *p;
    int fd;
    struct cd_obj *o;
    struct cd_dev *d;
    struct cd_attr *a;
    const char *err;

    dts = -1;
    if (path == 0 || mode == 0 || strncmp(mode, str_rb, 2) != 0 || strnicmp(path, str_cdda, 5) != 0)
        return 0;
    path += 5;
    buf = calloc(1, strlen(path) + 15);
    if (buf == 0)
        return 0;
    strcpy(buf, path);
    p = strchr(buf, '?');
    if (p) {
        *p++ = 0;
        if (strcmp(p, str_dts_no) == 0)
            dts = 0;
        else if (strcmp(p, str_dts_yes) == 0)
            dts = 1;
        else
            goto fail_buf;
    }
    while ((p = strrchr(buf, '/')) != 0 && p[1] == 0)
        *p = 0;
    p = strrchr(buf, '/');
    if (p == 0)
        goto fail_buf;
    track = strtol(p + 1, 0, 10);
    if (track == 0 && p[1] != '0')
        p = strrchr(buf, 0);
    else
        *p = 0;
    strcat(buf, str_info);
    fd = open(buf, 0);
    if (fd == -1)
        goto fail_buf;
    close(fd);
    *p = 0;
    o = calloc(1, sizeof(*o));
    if (o == 0) {
fail_buf:
        free(buf);
        return 0;
    }
    fd = open(buf, 0);
    if (fd == -1) {
        free(buf);
        free(o);
        return 0;
    }
    if (fcntl(fd, 2, 1) == -1) {
        free(buf);
        free(o);
        close(fd);
        return 0;
    }
    d = calloc(1, sizeof(*d));
    if (d == 0) {
        free(buf);
        free(o);
        close(fd);
        return 0;
    }
    o->ops = cd_ops;
    o->dev = d;
    if (pthread_mutex_init(d->mutex, 0) != 0) {
        free(buf);
        free(o);
        free(d);
        close(fd);
        return 0;
    }
    d->attrs = malloc(sizeof(struct cd_attrs));
    if (d->attrs == 0) {
        free(buf);
        free(o);
        pthread_mutex_destroy(d->mutex);
        free(d);
        close(fd);
        return 0;
    }
    *(struct cd_attrs *)d->attrs = cd_attr_tmpl;
    for (a = d->attrs; a->name; a++)
        a->off += (int)d;
    d->path = buf;
    d->fd = fd;
    d->dts = dts;
    d->err = err = FUN_0808ab60(d);
    if (err) {
        AoLog(2, str_err, err);
        goto fail;
    }
    if (track > d->ntracks) {
        AoLog(2, str_bad_track, track, d->ntracks);
        goto fail;
    }
    d->f398 = 0;
    d->f39c = 0;
    d->f394 = 0;
    d->f3a0 = 16;
    d->f3a8 = 0;
    d->start = d->tracks[track].start;
    d->cur = track;
    if (track == 0)
        d->first = 1;
    o->name = strdup(path - 5);
    if (o->name == 0) {
        AoLog(2, str_nomem);
fail:
        FUN_0808ac40(o);
        return 0;
    }
    if (ConnectServerInfo(getpid(), d->fd, &info) != -1 && (info.nd & 0xffff) == 0)
        d->local = 1;
    return o;
}
