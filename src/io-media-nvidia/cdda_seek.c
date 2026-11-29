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

struct cd_info {
    int f0;
    unsigned fourcc;
    int f8;
    int f12;
    int rate;
    char pad[0x408 - 20];
    int f408;
    int f40c;
    int f410;
    int f414;
    int f418;
    char pad2[0x438 - 0x41c];
    long long dur;
    int f440;
    int f444;
    int f448;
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

int FUN_0808bea0(struct cd_dev *d, struct cd_info *inf)
{
    if (!d || !inf)
        return 22;
    inf->f0 = 4;
    inf->f12 = 16;
    inf->f8 = 2;
    if (d->st.tracks[d->st.track].flags & 1)
        inf->fourcc = "CDDP"[0] << 24 | "CDDP"[1] << 16 | "CDDP"[2] << 8 | "CDDP"[3];
    else {
        inf->fourcc = "CDDA"[0] << 24 | "CDDA"[1] << 16 | "CDDA"[2] << 8 | "CDDA"[3];
        if (d->st.s3a6)
            inf->f8 = d->st.s3a6 >= 0 ? 6 : 0;
    }
    inf->f444 = 0;
    inf->rate = 44100;
    inf->f440 = 1411200;
    inf->dur = d->st.tracks[d->st.track].dur;
    inf->f408 = 0x9300;
    inf->f40c = 1;
    if (!d->st.readcd)
        d->st.readcd_ok = 0;
    if (d->st.readcd_ok) {
        inf->f414 = 0xb00;
        inf->f418 = 0xb0000;
    } else {
        inf->f414 = 0x300;
        inf->f418 = 0x80000;
    }
    inf->f410 = 2;
    inf->f448 = 8;
    return 0;
}

