/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
struct cd_track {
    unsigned start;
    unsigned end;
    int idx;
    int flags;
    long long dur;
};

struct cd_dev {
    char pad[0x374];
    int mutex[2];
    void *p37c;
    struct cd_track *tracks;
    int pad384[2];
    int ntracks;
    int cur;
};

int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);

long long FUN_0808b140(struct cd_dev *d)
{
    unsigned long long n;

    if (d == 0)
        return -1;
    pthread_mutex_lock(d->mutex);
    n = d->tracks[d->cur].end - d->tracks[d->cur].start;
    pthread_mutex_unlock(d->mutex);
    return n * 2352;
}

long long FUN_0808b1e0(void)
{
    return -1;
}
