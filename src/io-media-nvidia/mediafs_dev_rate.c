/* asmtree-cflags: -gcc=2.95 -O1 */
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
extern const char msg_bad_mode[] __asm__("s_082a16c8");
extern const char msg_rate_new[] __asm__("s_082a16f4");
extern const char msg_rate_old[] __asm__("s_082a1718");

void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");

int mdev_update_rate(struct mdev *d) __asm__("FUN_0807e480");

int mdev_update_rate(struct mdev *d)
{
    int rate = d->rate;
    int changed = 0;
    unsigned flags;

    if (d->st.mode == 1) {
        flags = 4;
        if (d->st.speed) {
            if (!d->st.trick) {
                rate = 1000;
            } else if (d->st.trick & 1) {
                flags |= 8;
                if (d->st.trick & 4) {
                    rate = d->st.speed * 1000;
                    __asm__ ("" : "+r" (rate));
                } else {
                    rate = 2000;
                    goto fast;
                }
            } else if (d->st.trick & 2) {
                flags |= 8;
                if (d->st.trick & 4)
                    rate = d->st.speed * -1000;
                else {
                    rate = -2000;
                fast:
                    d->x20 |= 4;
                    goto check;
                }
            } else
                goto check;
        } else {
            flags |= d->flags & 8;
            rate = d->rate;
            goto check;
        }
    } else if (d->st.mode == 2) {
        flags = 4;
        rate = 0;
    } else {
        if (d->st.mode)
            io_log(str_mediafs, 2, msg_bad_mode, d->st.mode);
        flags = 0;
        rate = 0;
    }
    d->x20 &= ~4;
check:
    if (flags != (d->flags & 12) || d->rate != rate) {
        io_log(str_mediafs, 7, msg_rate_new, rate, flags);
        io_log(str_mediafs, 7, msg_rate_old, d->rate, d->flags);
        d->rate = rate;
        d->flags = (d->flags & ~12) | flags;
        d->changed |= 8;
        changed = 1;
    }
    return changed;
}
