/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: strncasecmp=0x08045444 strlen=0x08045d20 calloc=0x08045510 malloc=0x08045300 memset=0x08045954 free=0x08045e64 sprintf=0x08045aec strcpy=0x08044fb8 strncpy=0x0804575c strcmp=0x08045a50 open=0x08045d38 AoLog=0x080453f0 read=0x08045714 memcmp=0x08045828 close=0x08045e10 write=0x08045534 unlink=0x08045768 pwrite=0x08045e04 fstat=0x08045570 __get_errno_ptr=0x08045684 */
struct stream {
    char *name;
    const void *ops;
    void *ctrl;
    void *handle;
};

struct opt {
    const char *name;
    const char *desc;
    int off;
    const void *def;
    int type;
};

struct opts {
    struct opt e[3];
};

struct tmp_h {
    int fd;
    int wfd;
    int f8;
    struct stream st;
    int close_file;
    int read_retry;
    struct opt *opts;
    char flags;
    char path[1];
};

struct tmp_stat {
    int ino[2];
    int size;
    int pad[15];
};

int strncasecmp(const char *a, const char *b, unsigned n);
unsigned strlen(const char *s);
void *calloc(unsigned n, unsigned size);
void *malloc(unsigned n);
void free(void *p);
int sprintf(char *d, const char *f, ...);
char *strcpy(char *d, const char *s);
char *strncpy(char *d, const char *s, unsigned n);
int strcmp(const char *a, const char *b);
int open(const char *path, int flags, ...);
void AoLog(int level, const char *fmt, ...);
int read(int fd, void *buf, int n);
int memcmp(const void *a, const void *b, unsigned n);
int close(int fd);
int write(int fd, const void *buf, int n);
int unlink(const char *path);
int pwrite(int fd, const void *buf, int n, int off);
int fstat(int fd, struct tmp_stat *st);
int *__get_errno_ptr(void);

extern const char s_prefix[] __asm__("s_082a3790");
extern const struct opts tmp_opts __asm__("d_082a37a8");
extern const char s_tmpfmt[] __asm__("s_082a3848");
extern const char s_rb[] __asm__("s_082a3850");
extern const char s_rd_fail[] __asm__("s_082a3854");
extern const char s_not_tmp[] __asm__("s_082a387c");
extern const char s_wb[] __asm__("s_082a3894");
extern const char s_wr_fail[] __asm__("s_082a3898");
extern const char s_wr_fail2[] __asm__("s_082a38bc");
extern const char s_hdr_fail[] __asm__("s_082a38e4");
extern const char s_magic[] __asm__("s_082a3788");
extern const char s_done[] __asm__("s_082a390e");
extern const char tmp_ops[] __asm__("d_082c49ac");

struct stream *FUN_0808d1e0(const char *url, const char *mode)
{
    const char *path;
    struct tmp_h *h;
    char *tmp;
    struct opt *e;
    int fd;
    int wfd;

    if (strncasecmp(url, s_prefix, 8) != 0)
        return 0;
    path = url + 8;
    h = calloc(1, strlen(url) + 42);
    if (h == 0)
        return 0;
    tmp = malloc(strlen(path) + 5);
    if (tmp == 0)
        return 0;
    {
    char m[4] = { 0 };
    char hdr[8];
    h->opts = malloc(60);
    if (h->opts == 0) {
        free(h);
        return 0;
    }
    __builtin_memcpy(h->opts, &tmp_opts, 60);
    for (e = h->opts; e->name; e++)
        e->off += (int)h;
    sprintf(tmp, s_tmpfmt, url + 8);
    h->st.name = strcpy(h->path, url);
    h->st.ops = tmp_ops;
    h->st.handle = h;
    strncpy(m, mode, 3);
    if (m[2] == ',')
        m[2] = 0;
    if (strcmp(m, s_rb) == 0) {
        fd = open(path, 0);
        if (fd < 0) {
            AoLog(3, s_rd_fail, path);
        } else {
            wfd = open(tmp, 32);
            if (wfd >= 0) {
                if (read(wfd, hdr, 8) != 8 || memcmp(hdr, s_magic, 7) != 0) {
                    close(wfd);
                    close(fd);
                    free(h->opts);
                    free(h);
                    free(tmp);
                    goto out;
                }
            } else {
                free(tmp);
                wfd = -1;
            }
            h->fd = fd;
            h->wfd = wfd;
            h->flags = (wfd == -1 || hdr[7] != 0) ? 4 : 0;
            return &h->st;
        }
        AoLog(3, s_not_tmp, path);
        close(fd);
    } else if (strcmp(m, s_wb) == 0) {
        fd = open(path, 0x301, 0666);
        if (fd < 0) {
            AoLog(3, s_wr_fail, tmp);
        } else {
            wfd = open(tmp, 0x121, 0666);
            if (wfd < 0) {
                AoLog(3, s_wr_fail2, path);
            } else if (write(wfd, s_magic, 8) != 8) {
                AoLog(3, s_hdr_fail, path);
                close(wfd);
                unlink(tmp);
            } else {
                h->flags = 1;
                h->fd = fd;
                h->wfd = wfd;
                free(tmp);
                return &h->st;
            }
            close(fd);
            unlink(path);
        }
    }
    }
    free(h->opts);
    free(h);
    free(tmp);
out:
    return 0;
}

int FUN_0808d5a0(int fd)
{
    return pwrite(fd, s_done, 1, 7);
}

int FUN_0808d5e0(struct stream *st)
{
    struct tmp_h *h = st->handle;
    int err = 0;
    int wfd = h->wfd;
    int fd = h->fd;
    char *name;

    if (wfd >= 0) {
        if (!(h->flags & 1)) {
            close(wfd);
        } else {
            if (!(h->flags & 4) && FUN_0808d5a0(wfd) <= 0)
                err = -1;
            close(wfd);
            name = malloc(strlen(h->path) + 5);
            if (name == 0) {
                err = -1;
            } else {
                sprintf(name, s_tmpfmt, h->path + 8);
                unlink(name);
                free(name);
            }
        }
    }
    free(h->opts);
    free(h);
    close(fd);
    return err;
}

long long FUN_0808d6e0(struct tmp_h *h)
{
    struct tmp_stat sb;

    if ((h->flags & 1) || (h->flags & 4)) {
        if (fstat(h->fd, &sb) == 0)
            return sb.size;
    } else {
        *__get_errno_ptr() = 16;
    }
    return -1;
}
