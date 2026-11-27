/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: mem_offset64=0x08045558 devctl=0x08045690 calloc=0x08045510 __divdi3_i4=0x08045630 free=0x08045e64 __get_errno_ptr=0x08045684 close=0x08045e10 pthread_mutex_destroy=0x08045c3c */
struct toc_ent {
    unsigned char res;
    unsigned char ctrl;
    unsigned char trk;
    unsigned char res2;
    unsigned addr;
};

struct cd_track {
    unsigned start;
    unsigned end;
    int idx;
    int flags;
    long long dur;
};

struct cd_dev {
    int fd;
    unsigned short len;
    unsigned char first;
    unsigned char last;
    struct toc_ent e[100];
    char pad[0x374 - 0x328];
    int mutex[2];
    void *p37c;
    struct cd_track *tracks;
    int pad384[2];
    int ntracks;
    char pad2[0x3bc - 0x390];
    void *p3bc;
};

struct cd_obj {
    char *name;
    int pad[2];
    struct cd_dev *dev;
};

struct cd_stat {
    int pad[5];
    int status;
    int pad2[18];
};

extern const char str_disk_error[] __asm__("s_082a2f14");
extern const char str_no_disc[] __asm__("s_082a2f48");
extern const char str_not_music[] __asm__("s_082a2f50");

int mem_offset64(const void *addr, int fd, unsigned len, long long *off, unsigned *contig);
int devctl(int fd, int dcmd, void *data, int n, int *info);
void *calloc(unsigned n, unsigned size);
void free(void *p);
int *__get_errno_ptr(void);
int close(int fd);
int pthread_mutex_destroy(void *m);

int FUN_0808a920(const void *p)
{
    long long off;

    if (mem_offset64(p, -1, 1, &off, 0) == -1)
        return -1;
    return off;
}

int FUN_0808a960(int fd)
{
    struct cd_stat st;

    if (devctl(fd, 0x40600c00, &st, 96, 0) != 0)
        st.status = 2;
    return !(st.status & 2);
}

int FUN_0808a9a0(struct cd_dev *d)
{
    int cnt = 1;
    int i;
    struct cd_track *t;
    struct toc_ent *e;

    if (devctl(d->fd, 0xc3240c36, &d->len, 0x324, 0) != 0)
        return 0;
    d->tracks = calloc(d->last + 1, sizeof(struct cd_track));
    if (d->tracks == 0)
        return 0;
    for (i = 0; i < d->last; i++) {
        e = &d->e[i];
        t = &d->tracks[cnt];
        if ((e->ctrl & 4) == 0 && e->addr < e[1].addr && e[1].addr != 0) {
            t->start = e->addr;
            t->end = e[1].addr;
            if (e[1].ctrl & 4)
                t->end += -11400;
            t->dur = (long long)((unsigned long long)(t->end - t->start) * 40000) / 3;
            t->idx = cnt;
            if (e->ctrl & 1)
                t->flags |= 1;
            d->tracks[0].dur += t->dur;
            cnt++;
        }
    }
    if (cnt <= 1) {
        free(d->tracks);
        d->tracks = 0;
        return -1;
    }
    cnt--;
    d->ntracks = cnt;
    d->tracks[0].start = d->tracks[1].start;
    d->tracks[0].end = d->tracks[cnt].end;
    d->tracks[0].idx = 0;
    return 1;
}

const char *FUN_0808ab60(struct cd_dev *d)
{
    if (!FUN_0808a960(d->fd)) {
        *__get_errno_ptr() = 2;
        return str_no_disc;
    }
    switch (FUN_0808a9a0(d)) {
    case 0:
        *__get_errno_ptr() = 9;
        return str_disk_error;
    case 1:
        break;
    case -1:
        *__get_errno_ptr() = 3;
        return str_not_music;
    }
    return 0;
}

int FUN_0808ac40(struct cd_obj *o)
{
    struct cd_dev *d;

    if (o == 0 || (d = o->dev) == 0)
        return 22;
    close(d->fd);
    free(d->tracks);
    free(d->p37c);
    free(d->p3bc);
    pthread_mutex_destroy(d->mutex);
    free(d);
    o->dev = 0;
    free(o->name);
    free(o);
    return 0;
}
