/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: devctl=0x08045690 */
struct mdev {
    int fd;
};

int devctl(int fd, int cmd, void *data, int n, int *info);

int mdev_get_data(struct mdev *d, void *data, int *len) __asm__("FUN_0807eb40");

int mdev_get_data(struct mdev *d, void *data, int *len)
{
    int info = 0;
    int r = devctl(d->fd, 0x40010e17, data, *len, &info);

    if (r == 0)
        *len = info;
    return r;
}
