/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: devctl=0x08045690 */
struct mdev {
    int fd;
    char p4[0x18 - 4];
    unsigned flags;
    char p1c[0x50 - 0x1c];
    unsigned short changed;
};

int devctl(int fd, int cmd, void *data, int n, int *info);

int mdev_stop_play(struct mdev *d) __asm__("FUN_0807eca0");

int mdev_stop_play(struct mdev *d)
{
    int r = 9;

    if (!(d->flags & 4)) {
        d->flags &= ~0xc;
        r = 0;
    } else if (d->flags & 4) {
        r = devctl(d->fd, 0xe0c, 0, 0, 0);
        if (r == 0) {
            d->flags &= ~0xc;
            d->changed |= 8;
        }
    }
    return r;
}
