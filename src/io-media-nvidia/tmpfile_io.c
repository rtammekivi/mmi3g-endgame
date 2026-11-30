/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: read=0x08045714 __get_errno_ptr=0x08045684 AoLog=0x080453f0 pread=0x08045b94 strerror=0x080450b4 usleep=0x080451f8 lseek=0x08045414 */
struct tmp_obj {
    int fd;
    int hdr_fd;
    int pos;
    int pad[4];
    int wait;
    int notify;
    int user;
    char flags;
};

extern const char str_read_err[] __asm__("s_082a3910");
extern const char str_hdr_err[] __asm__("s_082a3944");
extern const char str_eof[] __asm__("s_082a3970");

int read(int fd, void *buf, int n);
int *__get_errno_ptr(void);
void AoLog(int level, const char *fmt, ...);
int pread(int fd, void *buf, int n, int off);
char *strerror(int e);
int usleep(unsigned us);
int lseek(int fd, int off, int whence);

int FUN_0808d760(struct tmp_obj *o, char *buf, int n, unsigned min)
{
    int total = 0;
    char hdr;
    int fd;
    int r;

    if (n != 0) {
    fd = o->fd;
    for (;;) {
        r = read(fd, buf, n);
        if (r > 0) {
            total += r;
            if (total >= min)
                break;
            n -= r;
            if (n == 0)
                break;
            buf += r;
            continue;
        }
        if (r < 0) {
            AoLog(2, str_read_err, *__get_errno_ptr());
            if (total == 0)
                total = -1;
            break;
        }
        if (o->flags & 4)
            break;
        if (o->hdr_fd != -1) {
            r = pread(o->hdr_fd, &hdr, 1, 7);
            if (r <= 0) {
                AoLog(2, str_hdr_err, r != 0 ? strerror(*__get_errno_ptr()) : str_eof);
                if (total == 0)
                    total = -1;
                break;
            }
        }
        if (hdr == 0) {
            usleep(100000);
            if (o->wait == 0)
                continue;
            if (total)
                return total;
            total = -2;
            *__get_errno_ptr() = 260;
            break;
        }
        o->flags |= 4;
    }
    }
    return total;
}

long long FUN_0808d900(struct tmp_obj *o, char *buf, int n)
{
    int r;

    r = FUN_0808d760(o, buf, n, n);
    if (r > 0 && lseek(o->fd, -r, 1) < 0)
        r = -1;
    return r;
}

long long FUN_0808d960(struct tmp_obj *o, char *buf, int n)
{
    int r;

    r = FUN_0808d760(o, buf, n, 0);
    if (r > 0)
        o->pos += r;
    return r;
}

long long FUN_0808d9a0(struct tmp_obj *o, long long off, int whence)
{
    if (whence == 2 && !(o->flags & 5)) {
        *__get_errno_ptr() = 16;
        return -1;
    }
    off = lseek(o->fd, off, whence);
    if (off >= 0)
        o->pos = off;
    return off;
}
