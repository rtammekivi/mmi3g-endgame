/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: __divdi3_i4=0x08045630 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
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
    struct cam cam;
    int mutex[2];
    struct cd_state st;
    void *p3bc;
};


int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);

long long FUN_0808bc40(struct cd_dev *d, long long off, int whence)
{
    unsigned pos;

    if (!d)
        return -1;
    off /= 2352;
    pthread_mutex_lock(d->mutex);
    switch (whence) {
    case 0:
        pos = d->st.tracks[d->st.track].start + off;
        break;
    case 1:
        pos = d->cam.lba + off;
        break;
    case 2:
        pos = d->st.tracks[d->st.track].end - off;
        break;
    default:
        pthread_mutex_unlock(d->mutex);
        return -1;
    }
    d->cam.lba = pos;
    pthread_mutex_unlock(d->mutex);
    return off * 2352;
}

long long FUN_0808bda0(void)
{
    return -1;
}

long long FUN_0808bdc0(struct cd_dev *d)
{
    long long n;

    if (!d)
        return -1;
    pthread_mutex_lock(d->mutex);
    n = d->cam.lba - d->st.tracks[d->st.track].start;
    pthread_mutex_unlock(d->mutex);
    return n * 2352;
}


int FUN_0808be60(struct cd_dev *d, void **p, int *len)
{
    if (!d || !p || !len)
        return 22;
    *p = &d->len;
    *len = 0x324;
    return 0;
}
