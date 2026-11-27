/* asmtree-cflags: -gcc=2.95 -O1 */
#include "mediafs.h"

struct mfs_seek {
    int a;
    int b;
    long long off;
};

extern const char s_2wire[] __asm__("s_08296560");
extern const char s_gone[] __asm__("s_08296750");
extern const char s_group_read[] __asm__("s_08296778");
extern const char s_group_write[] __asm__("s_082967a0");
extern const char s_pcm_open[] __asm__("s_082967c8");
extern const char s_mixer_open[] __asm__("s_082967f0");

void *memset(void *s, int c, unsigned n);
int snd_mixer_group_read(int h, void *group);
int snd_mixer_group_write(int h, void *group);
int snd_pcm_open_preferred(int *h, int *card, int *dev, int mode);
int snd_mixer_open(int *h, int card, int dev);
int snd_pcm_close(int h);

void mfs_log(const char *mod, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int FUN_0807e760(int);
void FUN_0807e720(int);
void FUN_0807eca0(int);
void FUN_0807d800(int h, struct mfs_info *info, int n);
int FUN_0807b580(int h, int cmd, void *buf, int len);

int mfs_check(struct mfs *m) __asm__("FUN_08046300");
int mfs_start(struct mfs *m, int mute) __asm__("FUN_08046440");
int mfs_audio_open(struct mfs *m) __asm__("FUN_080465c0");
int mfs_resume(struct mfs *m) __asm__("FUN_080466a0");
int mfs_autostart(struct mfs *m) __asm__("FUN_080466e0");
void mfs_seek(struct mfs *m, int off) __asm__("FUN_08046740");
void mfs_update_size(struct mfs *m) __asm__("FUN_080467e0");
void mfs_nop(void) __asm__("FUN_08046840");

int mfs_check(struct mfs *m)
{
    struct mfs_seek s;
    int r;

    r = FUN_0807e760(m->x34);
    if (r == 9 || r == 48) {
        mfs_log(s_2wire, 2, s_gone, r);
        m->state = 1;
        s.a = 0x40001;
        s.b = 1;
        s.off = r;
        FUN_0807b580(m->h, 8, &s, 16);
        FUN_0807b580(m->h, 4, &m->xb0, 24);
    } else {
        FUN_0807e720(m->x34);
        FUN_0807d800(m->x34, &m->info, 1);
        m->x98 = m->info.x44;
        m->pos = m->info.st.size;
        m->st = m->info.st;
        m->sub.t = m->xa8 = m->x1b0 = m->st.time;
        m->sub.x14 = m->info.x48;
    }
    return r;
}

int mfs_start(struct mfs *m, int mute)
{
    int r, range, a, b;
    unsigned fl;

    if ((r = snd_mixer_group_read(m->mixer, &m->group)) < 0) {
        r = -r;
        mfs_log(s_2wire, 2, s_group_read, m->group.name, r);
        return r;
    }
    fl = m->flags;
    if (mute) {
        memset(m->group.values, 0, sizeof m->group.values);
        m->group.xfb8 = -1;
        fl |= 4;
    } else {
        range = m->group.max - m->group.min;
        a = b = m->sub.vol;
        if (m->sub.bal > 50)
            a -= b * (m->sub.bal - 50) / 50;
        else
            b -= b * (50 - m->sub.bal) / 50;
        m->group.values[0] = a * range / 100 + m->group.min;
        m->group.values[1] = b * range / 100 + m->group.min;
        m->group.xfb8 = 0;
        fl &= ~4;
    }
    if ((r = snd_mixer_group_write(m->mixer, &m->group)) < 0) {
        r = -r;
        mfs_log(s_2wire, 2, s_group_write, m->group.name, r);
    } else
        m->flags = fl;
    return r;
}

int mfs_audio_open(struct mfs *m)
{
    int card = -1, dev = 0;
    int r;

    r = snd_pcm_open_preferred(&m->pcm, &card, &dev, 0x1002);
    if (r < 0) {
        r = -r;
        mfs_log(s_2wire, 2, s_pcm_open, r);
    } else {
        r = snd_mixer_open(&m->mixer, card, 0);
        if (r >= 0)
            return 0;
        r = -r;
        mfs_log(s_2wire, 2, s_mixer_open, r);
        snd_pcm_close(m->pcm);
    }
    m->pcm = 0;
    return r;
}

int mfs_resume(struct mfs *m)
{
    if ((m->flags & 6) == 2)
        return mfs_start(m, 1);
    return 0;
}

int mfs_autostart(struct mfs *m)
{
    int r = 0;

    if ((*(unsigned *)&m->flags & 6) == 6 && m->sub.xcb == 0 && m->state == 4 && m->group.name[0] != 0)
        r = mfs_start(m, 0);
    return r;
}

void mfs_seek(struct mfs *m, int off)
{
    struct mfs_seek s;

    FUN_0807eca0(m->x34);
    mfs_resume(m);
    m->state = 1;
    m->flags |= 0x20;
    s.a = 1;
    s.b = 1;
    s.off = off;
    FUN_0807b580(m->h, 8, &s, 16);
    FUN_0807b580(m->h, 4, &m->xb0, 24);
}

void mfs_update_size(struct mfs *m)
{
    m->st.size = 0;
    FUN_0807b580(m->h, 2, &m->st, 32);
    m->pos = m->st.size;
}

void mfs_nop(void)
{
}

int mfs_check_gone(struct mfs *m) __asm__("FUN_08046860");

int mfs_check_gone(struct mfs *m)
{
    struct mfs_seek s;
    int r;

    r = FUN_0807e760(m->x34);
    if (r == 9 || r == 48) {
        mfs_log(s_2wire, 2, s_gone, r);
        m->state = 1;
        s.a = 0x40001;
        s.b = 1;
        s.off = r;
        FUN_0807b580(m->h, 8, &s, 16);
        FUN_0807b580(m->h, 4, &m->xb0, 24);
        return -1;
    }
    return 0;
}
