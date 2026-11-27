/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: devctl=0x08045690 open64=0x0804599c */
struct mdev_status {
    int x0;
    int track;
    char p8[0xc - 8];
    unsigned length;
    unsigned pos;
    int x14;
};

struct mdev {
    int fd;
    char p4[0xc - 4];
    char *dev;
    char p10[0x28 - 0x10];
    int x28;
    char p2c[0x38 - 0x2c];
    long long pos;
    long long length;
    char p48[0x50 - 0x48];
    unsigned short changed;
    char p52[0x68 - 0x52];
    struct mdev_status st;
};

extern const char str_mediafs[] __asm__("s_082a146c");
extern const char msg_status[] __asm__("s_082a173c");

int devctl(int fd, int cmd, void *data, int n, int *info);
int open64(const char *path, int flags, ...);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");

int mdev_get_status(struct mdev *d) __asm__("FUN_0807e760");

int mdev_get_status(struct mdev *d)
{
    int r = devctl(d->fd, 0x40180e12, &d->st, sizeof(d->st), 0);

    if (r) {
        if (r == 9 && (d->fd = open64(d->dev, 0)) >= 0)
            r = devctl(d->fd, 0x40180e12, &d->st, sizeof(d->st), 0);
    }
    if (r)
        io_log(str_mediafs, 2, msg_status, r);
    else {
        d->pos = d->st.pos;
        d->length = d->st.length;
        d->changed |= 2;
        d->x28 = d->st.x0;
    }
    return r;
}
