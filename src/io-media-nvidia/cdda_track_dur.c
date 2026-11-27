/* asmtree-cflags: -gcc=2.95 -O2 */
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


void *FUN_0808bfc0(struct cd_dev *d)
{
    struct cd_state *st;
    long long pos;

    if (d) {
        st = &d->st;
        if (st->tracks)
            pos = st->tracks[st->track].dur;
        else
            pos = 0;
        st->pos = pos;
        return d->p3bc;
    }
    return 0;
}
