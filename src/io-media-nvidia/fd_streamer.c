/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: memset=0x08045954 strncpy=0x0804575c strcmp=0x08045a50 open=0x08045d38 AoLog=0x080453f0 AoIterateHoldGet=0x080457f8 AoRelease=0x08045138 calloc=0x08045510 strdup=0x080458d0 close=0x08045e10 free=0x08045e64 fstat=0x08045570 read=0x08045714 lseek=0x08045414 _Ctype=0x083805a0 _Tolotab=0x0838059c */
struct stream {
    char *name;
    const void *ops;
    void *ctrl;
    void *handle;
};

struct fd_obj {
    int fd;
    int pos;
    struct stream st;
};

struct fd_open {
    struct stream *(*open)(const char *path, const char *mode, int fd);
};

struct fd_stat {
    int ino[2];
    int size;
    int size_hi;
    int pad[14];
};

extern const short *_Ctype;
extern const short *_Tolotab;
extern const char str_file[] __asm__("s_082a2e88");
extern const char str_rb[] __asm__("s_082a2e90");
extern const char str_wb[] __asm__("s_082a2e94");
extern const char str_open_fail[] __asm__("s_082a2e98");
extern const char str_fdopen[] __asm__("s_082a2ec0");
extern const char fd_ops[] __asm__("d_082c4890");

void *mem_set(void *p, int c, unsigned n) __asm__("memset");
char *strncpy(char *d, const char *s, unsigned n);
int strcmp(const char *a, const char *b);
int open(const char *path, int flags, ...);
void AoLog(int level, const char *fmt, ...);
void *AoIterateHoldGet(const char *name, int ver, int *cookie, void *iface);
void AoRelease(void *ctrl);
void *calloc(unsigned n, unsigned size);
char *strdup(const char *s);
int close(int fd);
void free(void *p);
int fstat(int fd, struct fd_stat *st);
int read(int fd, void *buf, int n);
int lseek(int fd, int off, int whence);

struct stream *FUN_0808a3e0(const char *path, const char *mode)
{
    char m[4];
    int cookie;
    struct fd_open *s;
    const char *p;
    const char *q;
    unsigned c;
    int fd;
    void *ctrl;
    struct stream *st;
    struct fd_obj *o;

    mem_set(m, 0, 4);
    fd = -1;
    cookie = 0;
    p = path;
    q = str_file;
    c = (unsigned char)*p++;
    while (c != 0 && _Tolotab[c] == *q) {
        c = (unsigned char)*p++;
        q++;
    }
    if (c == ':' && *q == 0)
        goto doit;
    while ((_Ctype[c] & 0x232) || c == '+' || c == '-' || c == '.')
        c = (unsigned char)*p++;
    if (c == ':')
        goto fail;
    p = path;
doit:
    strncpy(m, mode, 3);
    if (m[2] == ',')
        m[2] = 0;
    if (strcmp(m, str_rb) == 0)
        fd = open(p, 0);
    else if (strcmp(m, str_wb) == 0)
        fd = open(p, 0x301, 0666);
    if (fd < 0) {
        AoLog(2, str_open_fail, p, m);
        goto fail;
    }
    while ((ctrl = AoIterateHoldGet(str_fdopen, 100, &cookie, &s)) != 0) {
        st = s->open(p, mode, fd);
        if (st) {
            if (st->ctrl == 0)
                st->ctrl = ctrl;
            else
                AoRelease(ctrl);
            return st;
        }
        AoRelease(ctrl);
    }
    o = calloc(1, sizeof(*o));
    if (o == 0) {
        close(fd);
        goto fail;
    }
    o->fd = fd;
    o->st.ops = fd_ops;
    o->st.handle = o;
    o->st.name = strdup(path);
    if (o->st.name)
        return &o->st;
    close(fd);
    free(o);
fail:
    return 0;
}

int FUN_0808a660(struct stream *st)
{
    struct fd_obj *o = st->handle;

    close(o->fd);
    free(st->name);
    free(o);
    return 0;
}

long long FUN_0808a6a0(struct fd_obj *o)
{
    struct fd_stat sb;

    if (fstat(o->fd, &sb) != 0)
        return -1;
    return sb.size;
}

long long FUN_0808a6e0(struct fd_obj *o, void *buf, int n)
{
    int fd = o->fd;
    int r;

    r = read(fd, buf, n);
    if (r > 0 && lseek(fd, -r, 1) < 0)
        r = -1;
    return r;
}

long long FUN_0808a740(struct fd_obj *o, void *buf, int n)
{
    int r;

    r = read(o->fd, buf, n);
    if (r > 0)
        o->pos += r;
    return r;
}

long long FUN_0808a780(struct fd_obj *o, long long off, int whence)
{
    int r;

    r = lseek(o->fd, off, whence);
    if (r >= 0)
        o->pos = r;
    return r;
}
