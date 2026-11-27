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
void FUN_0807d800(int h, struct mfs_info *info, int n);

int mfs_tick(struct mfs *m) __asm__("FUN_08046000");
const struct mfs_dev *mfs_find_dev(const char *name) __asm__("FUN_08046120");
unsigned short mfs_poll(struct mfs *m, unsigned short mask) __asm__("FUN_08046180");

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

static inline unsigned mfs_bit(unsigned v, int n)
{
    return (v >> n) & 1;
}

unsigned short mfs_poll(struct mfs *m, unsigned short mask)
{
    FUN_0807d800(m->x34, &m->info, 1);
    if (mask) {
        if (mask & m->info.changed & 1) {
            m->x98 = m->info.x44;
            m->pos = m->info.st.size;
        }
        if (mask & m->info.changed & 2) {
            m->st = m->info.st;
            m->sub.t = m->xa8 = m->x1b0 = m->st.time;
            m->sub.x14 = m->info.x48;
        }
        if ((mask & m->info.changed & 8) && m->state > 1) {
            if (!(m->info.flags & 4))
                m->state = 1;
            else if ((m->info.flags & 4) && m->info.count == 0)
                m->state = 2;
            else if ((m->info.flags & 4) && m->info.count > 0)
                m->state = 4;
            m->sub.count = m->info.count;
            m->sub.flags |= mfs_bit(m->info.attr, 2);
        }
        if (mask & m->info.changed & 0x20)
            m->x100 = m->info.x72;
        if (mask & m->info.changed & 0x40)
            m->x101 = m->info.x73;
    }
    return m->info.changed;
}
