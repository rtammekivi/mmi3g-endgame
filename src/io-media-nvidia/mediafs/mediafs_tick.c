/* asmtree-cflags: -gcc=2.95 -O1 */
#include "mediafs.h"

struct mfs_dev {
    char pad[6];
    char name[46];
};

extern const struct mfs_dev mfs_devs[2] __asm__("d_082966e8");
extern unsigned mfs_tick_ms __asm__("d_083806f0");

int strcmp(const char *a, const char *b);
int clock_gettime(int id, struct timespec *ts);
extern const char s_clock_failed[] __asm__("s_08296570");
void mfs_error(struct mfs *m, int code, const char *msg) __asm__("FUN_0804a7a0");

int mfs_tick(struct mfs *m) __asm__("FUN_08046000");
const struct mfs_dev *mfs_find_dev(const char *name) __asm__("FUN_08046120");

int mfs_tick(struct mfs *m)
{
    unsigned long long ns;

    if (m->flags & 8) {
        if (clock_gettime(0, &m->ts)) {
            mfs_error(m, 1, s_clock_failed);
            return -1;
        }
        ns = m->ts.tv_nsec + (unsigned long long)mfs_tick_ms * 1000000;
        m->ts.tv_nsec = ns % 1000000000;
        m->ts.tv_sec += ns / 1000000000;
        m->flags |= 0x80;
    }
    return 0;
}

const struct mfs_dev *mfs_find_dev(const char *name)
{
    const struct mfs_dev *d = mfs_devs;

    do {
        if (strcmp(name, d->name) == 0)
            return d;
    } while (++d != mfs_devs + 2);
    return 0;
}
