/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: devctl=0x08045690 */
struct mdev_status {
    int x0;
    int track;
    unsigned char mode;
    char p9[0x18 - 9];
};

struct mdev {
    int fd;
    char p4[0x18 - 4];
    unsigned flags;
    int rate;
    unsigned x20;
    char p24[0x50 - 0x24];
    unsigned short changed;
    char p52[0x68 - 0x52];
    struct mdev_status st;
};

extern const char str_mediafs[] __asm__("s_082a146c");
extern const char msg_status[] __asm__("s_082a173c");

int devctl(int fd, int cmd, void *data, int n, int *info);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int mdev_check_track(struct mdev *d) __asm__("FUN_0807e720");

int mdev_set_mode(struct mdev *d, void *data, int len) __asm__("FUN_0807eba0");

int mdev_set_mode(struct mdev *d, void *data, int len)
{
    int r = devctl(d->fd, 0x80010e18, data, len, 0);

    if (r == 0) {
        r = devctl(d->fd, 0x40180e12, &d->st, sizeof(d->st), 0);
        if (r)
            io_log(str_mediafs, 2, msg_status, r);
        else {
            d->x20 &= ~4;
            if (d->st.mode == 2) {
                d->rate = 0;
                d->flags = (d->flags & ~0xc) | 4;
            } else if (d->st.mode == 1) {
                d->rate = 1000;
                d->flags = (d->flags & ~0xc) | 4;
            } else {
                d->rate = 0;
                d->flags &= ~0xc;
            }
            if (d->flags & 0x10) {
                mdev_check_track(d);
                d->flags &= ~0x10;
            }
            d->changed |= 8;
        }
    }
    return r;
}
