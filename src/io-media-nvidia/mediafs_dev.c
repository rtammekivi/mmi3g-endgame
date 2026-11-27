/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: devctl=0x08045690 */
struct mdev_info {
    int x0;
    char p4[0x38 - 4];
    unsigned short flags;
    unsigned char shuffle;
    unsigned char repeat;
    int x3c;
};

struct mdev {
    int fd;
    char p4[0x18 - 4];
    struct mdev_info info;
    char p58[0x80 - 0x58];
    unsigned pending;
};

extern const char str_mediafs[] __asm__("s_082a146c");
extern const char msg_get_shuffle[] __asm__("s_082a1474");
extern const char msg_get_repeat[] __asm__("s_082a1494");
extern const char msg_set_repeat[] __asm__("s_082a14b4");
extern const char msg_set_shuffle[] __asm__("s_082a14d4");

int devctl(int fd, int cmd, void *data, int n, int *info);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");

int mdev_get_modes(struct mdev *d) __asm__("FUN_0807d620");
int mdev_set_repeat(struct mdev *d, unsigned char v) __asm__("FUN_0807d700");
int mdev_set_shuffle(struct mdev *d, unsigned char v) __asm__("FUN_0807d780");
void mdev_get_info(struct mdev *d, struct mdev_info *info, int clear) __asm__("FUN_0807d800");

int mdev_get_modes(struct mdev *d)
{
    int fd = d->fd;
    unsigned char b[1];
    int r;

    r = devctl(fd, 0x40010e13, b, 1, 0);
    if (r)
        io_log(str_mediafs, 2, msg_get_shuffle, r);
    else {
        if (d->info.shuffle != b[0]) {
            d->info.shuffle = b[0];
            d->info.flags |= 0x20;
        }
        r = devctl(fd, 0x40010e15, b, 1, 0);
        if (r)
            io_log(str_mediafs, 2, msg_get_repeat, r);
        else if (d->info.repeat != b[0]) {
            d->info.repeat = b[0];
            d->info.flags |= 0x40;
        }
    }
    return r;
}

int mdev_set_repeat(struct mdev *d, unsigned char v)
{
    unsigned char b[1];
    int r;

    d->info.repeat = v;
    if (d->info.x0 == 0) {
        d->pending |= 1;
        return 0;
    }
    b[0] = v;
    r = devctl(d->fd, 0x80010e16, b, 1, 0);
    if (r)
        io_log(str_mediafs, 2, msg_set_repeat, r);
    return r;
}

int mdev_set_shuffle(struct mdev *d, unsigned char v)
{
    unsigned char b[1];
    int r;

    d->info.shuffle = v;
    if (d->info.x0 == 0) {
        d->pending |= 2;
        return 0;
    }
    b[0] = v;
    r = devctl(d->fd, 0x80010e14, b, 1, 0);
    if (r)
        io_log(str_mediafs, 2, msg_set_shuffle, r);
    return r;
}

void mdev_get_info(struct mdev *d, struct mdev_info *info, int clear)
{
    *info = d->info;
    if (clear)
        d->info.flags = 0;
}
