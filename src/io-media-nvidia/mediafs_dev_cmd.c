/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: devctl=0x08045690 */
struct mdev {
    int fd;
};

int devctl(int fd, int cmd, void *data, int n, int *info);

int mdev_command(struct mdev *d, int cmd) __asm__("FUN_0807d840");

int mdev_command(struct mdev *d, int cmd)
{
    int r = 0;
    int dcmd = 0;

    switch (cmd) {
    case 0:
        dcmd = 0xe0e;
        break;
    case 1:
        dcmd = 0xe0f;
        break;
    default:
        r = 22;
        break;
    }
    if (r == 0)
        r = devctl(d->fd, dcmd, 0, 0, 0);
    return r;
}
