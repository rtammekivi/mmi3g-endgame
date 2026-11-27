/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: lseek=0x08045414 */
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
