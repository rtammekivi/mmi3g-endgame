/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoLog=0x080453f0 __get_errno_ptr=0x08045684 __divdi3_i4=0x08045630 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c strerror=0x080450b4 */
struct cd_track {
    unsigned start;
    unsigned end;
    int idx;
    int flags;
    long long dur;
};

struct cd_state {
    int f0;
    struct cd_track *tracks;
    int has_bound;
    unsigned bound;
    unsigned max_bound;
    int track;
    int read_retry;
    int max_retry;
    int retries;
    unsigned nsectors;
    short readcd_ok;
    short s3a6;
    int readcd;
    int subch;
    long long pos;
    const char *errstr;
    void *p3bc;
};

struct cam {
    char ccb[52];
    unsigned lba;
};

struct cd_dev {
    int fd;
    unsigned short len;
    unsigned char first;
    unsigned char last;
    char toc[800];
    unsigned char sense[20];
    char ccb[56];
    int mutex[2];
    struct cd_state st;
};


extern const char s_entry[] __asm__("s_082a332c");
extern const char s_retry[] __asm__("s_082a3368");
extern const char s_timeout_en[] __asm__("s_082a33b4");
extern const char s_timeout_dis[] __asm__("s_082a3418");
extern const char s_fatal[] __asm__("s_082a347c");
extern const char s_drop[] __asm__("s_082a34b8");
extern const char s_invalid[] __asm__("s_082a2f7c");
extern const char s_nomem[] __asm__("s_082a2f08");
extern const char s_diskerr[] __asm__("s_082a2f14");

void AoLog(int level, const char *fmt, ...);
int *__get_errno_ptr(void);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
char *strerror(int err);
int FUN_0808b780(struct cd_dev *d, char *buf, unsigned count, int off, int readcd, int subch) __asm__("FUN_0808b780");

long long FUN_0808b920(struct cd_dev *d, char *buf, long long num)
{
    int readcd;
    int subch;
    unsigned nsectors;
    int max_retry;
    int read_retry;
    unsigned bound;
    unsigned total;
    unsigned count;
    unsigned n;
    unsigned lba;
    int trk;
    int err;
    int r;

    if (!d || !buf || num < 2352) {
        AoLog(3, s_entry, num);
        *__get_errno_ptr() = 22;
        return -1;
    }
    if (num == 0)
        return 0;
    count = num / 2352;
    total = 0;
    pthread_mutex_lock(d->mutex);
    bound = d->st.bound;
    readcd = d->st.readcd;
    subch = d->st.subch;
    trk = d->st.track;
    lba = ((struct cam *)d->ccb)->lba;
    max_retry = d->st.max_retry;
    read_retry = d->st.read_retry;
    nsectors = d->st.nsectors;
    pthread_mutex_unlock(d->mutex);
    if (bound)
        trk = bound;
    if (lba >= d->st.tracks[trk].end || lba < d->st.tracks[trk].start)
        return 0;
    if (lba + count > d->st.tracks[trk].end)
        count = d->st.tracks[trk].end - lba;
    while (count) {
        n = nsectors;
        if (n > count)
            n = count;
        err = FUN_0808b780(d, buf, n, total, readcd, subch);
        if (err == 0) {
            count -= n;
            total += n * 2352;
            ((struct cam *)d->ccb)->lba += n;
            d->st.errstr = 0;
            d->st.retries = max_retry;
        } else {
            if (err == 5 || err == 6 || err == 11 || err == 4 || err == 122) {
                if (read_retry) {
                    if (d->st.retries > 0) {
                        d->st.retries--;
                        AoLog(3, s_retry, max_retry - d->st.retries, max_retry);
                        return -2;
                    }
                    AoLog(2, s_timeout_en, max_retry - d->st.retries, max_retry);
                    return -1;
                }
                r = --d->st.retries;
                if (r > 0)
                    continue;
                AoLog(2, s_timeout_dis, max_retry - r, max_retry);
                return -1;
            }
            AoLog(2, s_fatal, err, strerror(err));
            if (err == 22) {
                d->st.errstr = s_invalid;
            } else if (err == 12) {
                unsigned ns = nsectors >> 1;
                nsectors = ns;
                if (ns) {
                    AoLog(3, s_drop, d->st.nsectors, ns);
                    pthread_mutex_lock(d->mutex);
                    d->st.nsectors = ns;
                    pthread_mutex_unlock(d->mutex);
                    continue;
                }
                d->st.errstr = s_nomem;
            } else {
                d->st.errstr = s_diskerr;
            }
        }
        if (d->st.errstr)
            return -1;
    }
    return total;
}
