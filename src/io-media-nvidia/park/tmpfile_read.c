/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: read=0x08045714 __get_errno_ptr=0x08045684 AoLog=0x080453f0 pread=0x08045b94 strerror=0x080450b4 usleep=0x080451f8 */
struct tmp_obj {
    int fd;
    int hdr_fd;
    int pos;
    int pad[4];
    int wait;
    int notify;
    int user;
    unsigned char flags;
};

struct tmp_chan {
    char pad[0x408];
    int a;
    int b;
    int c;
    int d;
    int e;
    char pad2[0x448 - 0x41c];
    int f;
};

struct tmp_opt {
    const char *name;
    const char *desc;
    int off;
    void *type;
    int flags;
};

extern const char str_read_err[] __asm__("s_082a3910");
extern const char str_hdr_err[] __asm__("s_082a3944");
extern const char str_eof[] __asm__("s_082a3970");
extern struct tmp_opt tmp_opts[] __asm__("d_082a37a8");

int read(int fd, void *buf, int n);
int *__get_errno_ptr(void);
void AoLog(int level, const char *fmt, ...);
int pread(int fd, void *buf, int n, int off);
char *strerror(int e);
int usleep(unsigned us);

int FUN_0808d760(struct tmp_obj *o, char *buf, int n, unsigned min)
{
    int total = 0;
    char hdr;
    int fd;
    int r;
    const char *msg;
    const char *fmt;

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
            fmt = str_read_err;
            AoLog(2, fmt, *__get_errno_ptr());
            goto fail;
        }
        if (o->flags & 4)
            break;
        if (o->hdr_fd != -1) {
            r = pread(o->hdr_fd, &hdr, 1, 7);
            if (r <= 0) {
                fmt = str_hdr_err;
                if (r != 0)
                    msg = strerror(*__get_errno_ptr());
                else
                    msg = str_eof;
                AoLog(2, fmt, msg);
fail:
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
                break;
            total = -2;
            *__get_errno_ptr() = 260;
            break;
        }
        o->flags |= 4;
    }
    }
    return total;
}
