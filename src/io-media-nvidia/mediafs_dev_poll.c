/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: devctl=0x08045690 */
struct mdev {
    int fd;
    char p4[0x18 - 4];
    unsigned flags;
    int x1c;
    unsigned x20;
    int track;
    char p28[0x50 - 0x28];
    unsigned short changed;
    char p52[0x60 - 0x52];
    unsigned long long *limit;
    unsigned short x64;
    char p66[0x6c - 0x66];
    int x6c;
    char p70[0x72 - 0x70];
    unsigned short x72;
    char p74[0x78 - 0x74];
    unsigned pos;
};

int devctl(int fd, int cmd, void *data, int n, int *info);
int mdev_read_info(int fd, char **bufs) __asm__("FUN_0807d8e0");

int mdev_check_end(struct mdev *d) __asm__("FUN_0807e620");
int mdev_check_info(struct mdev *d, char **bufs) __asm__("FUN_0807e6e0");
int mdev_check_track(struct mdev *d) __asm__("FUN_0807e720");

int mdev_check_end(struct mdev *d)
{
    int r = 0;

    if ((d->flags & 6) == 6 && *d->limit != 0 && d->pos >= *d->limit) {
        if (d->x20 & 2) {
            d->x1c = 0;
            devctl(d->fd, 0xe0c, 0, 0, 0);
            d->flags &= ~0xc;
            d->changed |= 8;
            r = 1;
        } else
            devctl(d->fd, 0xe0e, 0, 0, 0);
    }
    return r;
}

int mdev_check_info(struct mdev *d, char **bufs)
{
    int r = 0;

    if (d->x72 != d->x64) {
        d->x64 = d->x72;
        d->changed |= 4;
        r = mdev_read_info(d->fd, bufs);
    }
    return r;
}

int mdev_check_track(struct mdev *d)
{
    int r = 0;
    int n = d->x6c + 1;

    if ((d->flags & 4) && d->track && d->track != n) {
        d->changed |= 1;
        r = 1;
    }
    d->track = n;
    return r;
}
