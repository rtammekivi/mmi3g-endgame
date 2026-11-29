/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: __get_errno_ptr=0x08045684 lseek=0x08045414 */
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

int *__get_errno_ptr(void);
int lseek(int fd, int off, int whence);
int FUN_0808d760(struct tmp_obj *o, char *buf, int n, unsigned min);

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
