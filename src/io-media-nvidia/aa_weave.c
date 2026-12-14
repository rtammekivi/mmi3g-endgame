int open(const char *path, int flags, ...);
int read(int fd, void *buf, unsigned n);
int close(int fd);

int aa_weave(void *cap);

int aa_vfshift = 0;

static int weave;
static int shift;
static unsigned calls;

static int read_int(const char *path, int dflt)
{
    char b[8];
    int fd = open(path, 0);
    int n, i, v = 0, neg = 0;
    if (fd < 0)
        return dflt;
    n = read(fd, b, sizeof b);
    close(fd);
    for (i = 0; i < n; i++) {
        if (i == 0 && b[i] == '-')
            neg = 1;
        else if (b[i] >= '0' && b[i] <= '9')
            v = v * 10 + b[i] - '0';
        else
            break;
    }
    return neg ? -v : v;
}

int aa_weave(void *cap)
{
    int on;
    if (!(calls++ & 63)) {
        weave = read_int("/fs/tmpfs/aa_vweave", 1) == 1;
        shift = read_int("/fs/tmpfs/aa_vfshift", 0);
        if (shift > 3)
            shift = 3;
        if (shift < -3)
            shift = -3;
    }
    on = weave && *(char **)((char *)cap + 0x494) == (char *)cap + 0x444;
    aa_vfshift = on ? shift : 0;
    return on;
}

long time(long *t);
int sprintf(char *s, const char *fmt, ...);
void iom_dbg_line(const char *line, int len);

void aa_capstat(void *cap);

static struct {
    long t;
    unsigned sent, drop, renders, ticks;
    int minfree, maxpend;
} cs;

void aa_capstat(void *cap)
{
    char *c = cap;
    char *w = *(char **)(c + 0x210);
    int fr = *(int *)(c + 0x360), pend = *(int *)(c + 0x330);
    unsigned sent, drop;
    long now;
    char line[96];
    if (*(char **)(c + 0x494) != c + 0x444 || !w)
        return;
    cs.renders++;
    if (cs.renders == 1 || fr < cs.minfree)
        cs.minfree = fr;
    if (pend > cs.maxpend)
        cs.maxpend = pend;
    if (++cs.ticks & 15)
        return;
    now = time(0);
    if (!cs.t) {
        cs.t = now;
        return;
    }
    if (now - cs.t < 5)
        return;
    sent = *(unsigned *)(w + 0x124);
    drop = *(unsigned *)(w + 0xf0);
    if (sent < cs.sent || drop < cs.drop)
        cs.sent = cs.drop = 0;
    iom_dbg_line(line, sprintf(line, "cap %lds sent %u drop %u renders %u minfree %d maxpend %d\n", now - cs.t,
                               sent - cs.sent, drop - cs.drop, cs.renders, cs.minfree, cs.maxpend));
    cs.t = now;
    cs.sent = sent;
    cs.drop = drop;
    cs.renders = 0;
    cs.maxpend = 0;
}
