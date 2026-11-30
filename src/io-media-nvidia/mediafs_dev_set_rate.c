/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: devctl=0x08045690 __sdivsi3_i4=0x08045000 */
struct mdev_status {
    int x0;
    int track;
    unsigned char mode;
    unsigned char trick;
    char pa[0x14 - 0xa];
    int speed;
};

struct mdev {
    int fd;
    int fd2;
    char p8[0x18 - 8];
    unsigned flags;
    int rate;
    unsigned x20;
    int x24;
    char p28[0x50 - 0x28];
    unsigned short changed;
    char p52[0x68 - 0x52];
    struct mdev_status st;
};

extern const char str_mediafs[] __asm__("s_082a146c");
extern const char msg_status[] __asm__("s_082a173c");
extern const char msg_rewind[] __asm__("s_082a175c");

int devctl(int fd, int cmd, void *data, int n, int *info);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int mdev_check_track(struct mdev *d) __asm__("FUN_0807e720");

int mdev_set_rate(struct mdev *d, int rate) __asm__("FUN_0807e840");

int mdev_set_rate(struct mdev *d, int rate)
{
    int r;
    unsigned f = 0;
    int v;
    int cmd;

    if (d->flags & 16) {
        if (d->rate < 0) {
            io_log(str_mediafs, 2, msg_rewind);
            return 22;
        }
        d->x24 = 0;
        d->changed |= 1;
    }
    if (rate == 0) {
        r = devctl(d->fd, 0xe0c, 0, 0, 0);
        if (r)
            return r;
        f |= 4;
    } else if ((unsigned)(rate - 1) <= 999) {
        if (d->flags & 8) {
            v = 1;
            r = devctl(d->fd, 0x80040e10, &v, 4, 0);
            if (r)
                return r;
        }
        cmd = d->flags & 16 ? 0xe0a : 0xe0d;
        if (cmd == 0xe0a) {
            r = devctl(d->fd2, cmd, 0, 0, 0);
            if (r)
                return r;
        } else {
            r = devctl(d->fd, cmd, 0, 0, 0);
            if (r)
                return r;
        }
        f |= 4;
    } else if (rate > 1000) {
        cmd = d->flags & 16 ? 0xe0a : 0xe0d;
        if (cmd == 0xe0a) {
            r = devctl(d->fd2, cmd, 0, 0, 0);
            if (r)
                return r;
        } else {
            r = devctl(d->fd, cmd, 0, 0, 0);
            if (r)
                return r;
        }
        v = rate / 1000;
        r = devctl(d->fd, 0x80040e10, &v, 4, 0);
        if (r)
            return r;
        f |= 12;
    } else if (rate < 0) {
        cmd = d->flags & 16 ? 0xe0a : 0xe0d;
        if (cmd == 0xe0a) {
            r = devctl(d->fd2, cmd, 0, 0, 0);
            if (r)
                return r;
        } else {
            r = devctl(d->fd, cmd, 0, 0, 0);
            if (r)
                return r;
        }
        v = (999 - rate) / 1000;
        r = devctl(d->fd, 0x80040e11, &v, 4, 0);
        if (r)
            return r;
        f |= 12;
    }
    d->flags = (d->flags & ~12) | f;
    d->rate = rate;
    r = devctl(d->fd, 0x40180e12, &d->st, sizeof(d->st), 0);
    if (r) {
        io_log(str_mediafs, 2, msg_status, r);
        return r;
    }
    if (d->st.speed && (d->st.trick & 3)) {
        if (d->st.trick & 4) {
            int n = d->st.speed * 1000;

            d->rate = n;
            if (d->st.trick & 2)
                d->rate = -n;
        } else {
            d->x20 |= 4;
            goto done;
        }
    }
    d->x20 &= ~4;
done:
    if (r == 0) {
        if (d->flags & 16) {
            mdev_check_track(d);
            d->flags &= ~16;
        }
        d->changed |= 8;
    }
    return r;
}
