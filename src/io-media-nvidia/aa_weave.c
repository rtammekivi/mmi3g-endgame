int open(const char *path, int flags, ...);
int read(int fd, void *buf, unsigned n);
int close(int fd);

int clock_gettime(int id, void *ts);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);

int aa_weave(void *cap);
void aa_switches(void);
int aa_single(int first);
int aa_early_skip(void *sink, void *surf);
void aa_early_mark(void *surf, int on);
void aa_wait_begin(void *sink);
void aa_wait_end(void);
void aa_lat_reset(void);
void aa_lat_push(unsigned k, unsigned len);
void aa_lat_cap(void *worker);
int sprintf(char *s, const char *fmt, ...);
void iom_dbg_line(const char *line, int len);

int aa_vfshift = 0;
int aa_vstock = 0;
int aa_vsingle = 0;
int aa_vfield = 0;
int aa_vpci = 0;
int aa_vsrc1 = 0;
unsigned aa_vearly_n = 0;
unsigned aa_cap_late = 0;

static int weave;
static int shift;
static int one;
static int field;
static int single;
static unsigned calls;
static unsigned skipped;
static int trace;
static int trace_armed;

static unsigned mono_ms(void)
{
    long ts[2];
    clock_gettime(2, ts);
    return (unsigned)ts[0] * 1000 + ts[1] / 1000000;
}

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

void aa_switches(void)
{
    int t;
    weave = read_int("/fs/tmpfs/aa_vweave", 1) == 1;
    shift = read_int("/fs/tmpfs/aa_vfshift", 0);
    if (shift > 3)
        shift = 3;
    if (shift < -3)
        shift = -3;
    aa_vstock = read_int("/fs/tmpfs/aa_vpoll", 1) == 0;
    field = read_int("/fs/tmpfs/aa_vfield", 0) == 1;
    one = field || read_int("/fs/tmpfs/aa_vone", 1) == 1;
    aa_vfield = field && weave && shift == 0;
    aa_vpci = read_int("/fs/tmpfs/aa_vpci", 0);
    t = read_int("/fs/tmpfs/aa_vtrace", 0);
    if (t > 0 && !trace_armed)
        trace = t > 4000 ? 4000 : t;
    trace_armed = t > 0;
}

int aa_weave(void *cap)
{
    int on;
    if (!(calls++ & 63))
        aa_switches();
    on = weave && *(char **)((char *)cap + 0x494) == (char *)cap + 0x444;
    aa_vfshift = on ? shift : 0;
    aa_vsingle = on && one;
    return on;
}

int aa_single(int first)
{
    if (first)
        single = aa_vsingle;
    return single;
}

static struct {
    unsigned t0, n, queued, queuedmax, wait, waitmax, unknown;
} rs;

static int ring_queued(void *sink)
{
    char *b;
    unsigned i, n, busy = 0;
    if (**(void ***)sink != (void *)0x08112400)
        return -1;
    b = *(char **)((char *)sink + 256);
    n = *(unsigned *)((char *)sink + 260);
    if (!b || n > 4)
        return -1;
    for (i = 0; i < n; i++)
        busy += *(int *)(b + i * 20 + 12) <= 0;
    return busy ? busy - 1 : 0;
}

static void *early[8];
static struct {
    int count;
    unsigned owner;
} early_lock __attribute__((section(".newdata"))) = { 0x80000000, 0xffffffff };

void aa_early_mark(void *surf, int on)
{
    unsigned i, at = 8;
    pthread_mutex_lock(&early_lock);
    for (i = 0; i < 8; i++) {
        if (early[i] == surf) {
            at = i;
            break;
        }
        if (!early[i] && at == 8)
            at = i;
    }
    if (at < 8)
        early[at] = on ? surf : 0;
    pthread_mutex_unlock(&early_lock);
}

int aa_early_skip(void *sink, void *surf)
{
    unsigned i;
    pthread_mutex_lock(&early_lock);
    for (i = 0; i < 8 && early[i] != surf; i++)
        ;
    if (i < 8)
        early[i] = 0;
    pthread_mutex_unlock(&early_lock);
    if (i == 8)
        return 0;
    if (ring_queued(sink) < 1)
        return 0;
    skipped++;
    return 1;
}

void aa_wait_begin(void *sink)
{
    int q = ring_queued(sink);
    rs.t0 = mono_ms();
    rs.unknown += q < 0;
    if (q > 0) {
        rs.queued += q;
        if ((unsigned)q > rs.queuedmax)
            rs.queuedmax = q;
    }
}

void aa_wait_end(void)
{
    unsigned d = mono_ms() - rs.t0;
    rs.n++;
    rs.wait += d;
    if (d > rs.waitmax)
        rs.waitmax = d;
}

int nv_parse_id(void *self, unsigned *a, unsigned *b, unsigned *c) __asm__("FUN_080a0400");

static struct {
    unsigned at[64];
    unsigned pushed, prev, lone;
    int armed, ok, off, told;
    unsigned last, last_ms, seen, fresh, same, n, sum, min, max, moved;
} ls;

static void lat_calibrate(int off)
{
    if (!ls.ok || ls.off != off)
        ls.moved++;
    ls.off = off;
    ls.ok = 1;
}

void aa_lat_reset(void)
{
    ls.pushed = 0;
    ls.ok = 0;
    ls.armed = 0;
    ls.told = 0;
}

void aa_lat_push(unsigned k, unsigned len)
{
    unsigned now = mono_ms();
    if (trace > 0) {
        char line[64];
        trace--;
        iom_dbg_line(line, sprintf(line, "tp %u k %u len %u\n", now, k, len));
    }
    if (k && now - ls.prev >= 500 && ls.seen && ls.last_ms - ls.prev < now - ls.prev && now - ls.last_ms >= 100) {
        lat_calibrate(ls.last - (k - 1));
        ls.armed = 0;
    } else if (!k || (!ls.ok && now - ls.prev >= 500)) {
        ls.lone = k;
        ls.armed = 1;
    }
    ls.prev = now;
    ls.at[k & 63] = now;
    ls.pushed = k + 1;
}

void aa_lat_cap(void *worker)
{
    unsigned a, id, c, now, k, d;
    if (nv_parse_id(worker, &a, &id, &c) < 0)
        return;
    if (trace > 0) {
        char line[64];
        trace--;
        iom_dbg_line(line, sprintf(line, "tc %u id %u %s\n", mono_ms(), id,
                                   ls.seen && id == ls.last ? "same" : "new"));
    }
    if (ls.seen && id == ls.last) {
        ls.same++;
        return;
    }
    ls.seen = 1;
    ls.last = id;
    ls.fresh++;
    if (!ls.told) {
        int fd = open("/fs/tmpfs/aa_picture", 0x301, 0666);
        ls.told = 1;
        if (fd >= 0)
            close(fd);
    }
    now = mono_ms();
    ls.last_ms = now;
    if (ls.armed && now - ls.at[ls.lone & 63] >= 40) {
        ls.armed = 0;
        if (now - ls.at[ls.lone & 63] < 400)
            lat_calibrate(id - ls.lone);
    }
    if (!ls.ok)
        return;
    k = id - ls.off;
    if (k >= ls.pushed || ls.pushed - k > 60)
        return;
    d = now - ls.at[k & 63];
    if (d > 2000)
        return;
    if (!ls.n || d < ls.min)
        ls.min = d;
    if (d > ls.max)
        ls.max = d;
    ls.sum += d;
    ls.n++;
}

long time(long *t);

void aa_capstat(void *cap);

static struct {
    long t;
    unsigned sent, drop, renders, ticks, late, early, skip;
    int minfree, maxpend;
} cs;

void aa_capstat(void *cap)
{
    char *c = cap;
    char *w = *(char **)(c + 0x210);
    int fr = *(int *)(c + 0x360), pend = *(int *)(c + 0x330);
    unsigned sent, drop, late;
    long now;
    char line[192];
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
    late = aa_cap_late;
    if (sent < cs.sent || drop < cs.drop)
        cs.sent = cs.drop = 0;
    iom_dbg_line(line, sprintf(line, "cap %lds sent %u drop %u renders %u minfree %d maxpend %d late %u poll %d "
                                     "one %d field %d early %u skip %u\n",
                               now - cs.t, sent - cs.sent, drop - cs.drop, cs.renders, cs.minfree, cs.maxpend,
                               late - cs.late, !aa_vstock, aa_vsingle, aa_vfield, aa_vearly_n - cs.early,
                               skipped - cs.skip));
    iom_dbg_line(line, sprintf(line, "lat %lds new %u same %u push-cap %u/%u/%u ms of %u (off %d, moved %u) "
                                     "ring %d.%u max %u wait %u/%u ms of %u\n",
                               now - cs.t, ls.fresh, ls.same, ls.min, ls.n ? ls.sum / ls.n : 0, ls.max, ls.n,
                               ls.off, ls.moved, rs.unknown ? -1 : rs.n ? (int)(rs.queued / rs.n) : 0,
                               rs.n ? rs.queued * 10 / rs.n % 10 : 0, rs.queuedmax, rs.n ? rs.wait / rs.n : 0,
                               rs.waitmax, rs.n));
    ls.fresh = ls.same = ls.n = ls.sum = ls.min = ls.max = 0;
    rs.n = rs.queued = rs.queuedmax = rs.wait = rs.waitmax = rs.unknown = 0;
    cs.early = aa_vearly_n;
    cs.skip = skipped;
    cs.t = now;
    cs.sent = sent;
    cs.drop = drop;
    cs.late = late;
    cs.renders = 0;
    cs.maxpend = 0;
}
