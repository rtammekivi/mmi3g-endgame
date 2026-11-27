int open(const char *path, int flags, ...);
int read(int fd, void *buf, unsigned n);
int write(int fd, const void *buf, unsigned n);
long lseek(int fd, long off, int whence);
int close(int fd);
void exit(int status);

#define O_RDONLY 0
#define O_RDWR 2
#define MAXDIFF (256 * 1024)
#define MAXENT 4096
#define MAXRUN 32

struct ent {
    unsigned addr;
    int n;
    unsigned char old[MAXRUN], new[MAXRUN];
};

static char diff[MAXDIFF];
static struct ent ents[MAXENT];
static unsigned char cur[MAXRUN];

static void out(const char *s)
{
    const char *e = s;

    while (*e)
        e++;
    write(1, s, e - s);
}

static void outhex(unsigned v, int digits)
{
    char b[9];
    int i;

    for (i = digits - 1; i >= 0; i--, v >>= 4)
        b[i] = "0123456789abcdef"[v & 15];
    b[digits] = 0;
    out(b);
}

static void outdec(unsigned v)
{
    static const unsigned p10[] = {1000000000, 100000000, 10000000, 1000000, 100000, 10000, 1000, 100, 10, 1};
    char b[11], *p = b;
    int i;

    for (i = 0; i < 10; i++) {
        char d = '0';

        while (v >= p10[i]) {
            v -= p10[i];
            d++;
        }
        if (d != '0' || p != b || i == 9)
            *p++ = d;
    }
    *p = 0;
    out(b);
}

static void fail(const char *msg, unsigned addr)
{
    out("mmipoke: ");
    out(msg);
    if (addr) {
        out(" at ");
        outhex(addr, 8);
    }
    out("\n");
    exit(2);
}

static int hexval(int c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

static const char *skip(const char *p)
{
    while (*p == ' ' || *p == '\t')
        p++;
    return p;
}

static const char *bytes(const char *p, unsigned char *b, int *n)
{
    int hi, lo;

    p = skip(p);
    *n = 0;
    while ((hi = hexval(p[0])) >= 0 && (lo = hexval(p[1])) >= 0) {
        if (*n == MAXRUN)
            return 0;
        b[(*n)++] = hi << 4 | lo;
        p += 2;
    }
    return p;
}

static int parse(void)
{
    const char *p = diff;
    int count = 0;

    while (*p) {
        const char *q = skip(p);

        if (*q && *q != '\n' && *q != '#') {
            struct ent *e = &ents[count];
            int d, m;

            if (count == MAXENT)
                fail("too many diff lines", 0);
            e->addr = 0;
            if (hexval(*q) < 0)
                fail("bad diff line", 0);
            while ((d = hexval(*q)) >= 0) {
                e->addr = e->addr << 4 | d;
                q++;
            }
            if (!(q = bytes(q, e->old, &e->n)) || !(q = bytes(q, e->new, &m)) || m != e->n || !m)
                fail("bad diff line", e->addr);
            q = skip(q);
            if (*q && *q != '\n')
                fail("bad diff line", e->addr);
            count++;
        }
        while (*p && *p != '\n')
            p++;
        if (*p)
            p++;
    }
    return count;
}

static int at(int fd, unsigned addr, void *buf, int n, int wr)
{
    if (lseek(fd, (long)addr, 0) != (long)addr)
        return 0;
    return (wr ? write(fd, buf, n) : read(fd, buf, n)) == n;
}

static int same(const unsigned char *a, const unsigned char *b, int n)
{
    while (n--)
        if (*a++ != *b++)
            return 0;
    return 1;
}

int main(int argc, char **argv)
{
    char path[40], *p;
    const char *s;
    int mode, fd, len, n, count, i, j;
    unsigned nstock = 0, npatched = 0, nother = 0, nbytes = 0;

    if (argc != 4)
        fail("usage: mmipoke check|apply|revert <pid> <diff>", 0);
    mode = argv[1][0] == 'c' ? 0 : argv[1][0] == 'a' ? 1 : argv[1][0] == 'r' ? 2 : -1;
    if (mode < 0)
        fail("unknown mode", 0);
    if ((fd = open(argv[3], O_RDONLY)) < 0)
        fail("cannot open diff", 0);
    len = 0;
    while (len < MAXDIFF - 1 && (n = read(fd, diff + len, MAXDIFF - 1 - len)) > 0)
        len += n;
    close(fd);
    diff[len] = 0;
    count = parse();

    p = path;
    for (s = "/proc/"; *s; )
        *p++ = *s++;
    for (s = argv[2]; *s && p < path + 30; )
        *p++ = *s++;
    for (s = "/as"; *s; )
        *p++ = *s++;
    *p = 0;
    if ((fd = open(path, mode ? O_RDWR : O_RDONLY)) < 0)
        fail("cannot open process address space", 0);

    for (i = 0; i < count; i++) {
        struct ent *e = &ents[i];

        if (!at(fd, e->addr, cur, e->n, 0))
            fail("cannot read", e->addr);
        if (same(cur, e->old, e->n))
            nstock++;
        else if (same(cur, e->new, e->n))
            npatched++;
        else {
            nother++;
            out("unexpected bytes at ");
            outhex(e->addr, 8);
            out(":");
            for (j = 0; j < e->n; j++) {
                out(" ");
                outhex(cur[j], 2);
            }
            out("\n");
        }
    }
    out("stock ");
    outdec(nstock);
    out(" patched ");
    outdec(npatched);
    out(" other ");
    outdec(nother);
    out("\n");
    if (nother)
        fail("nothing written", 0);

    if (mode) {
        for (i = 0; i < count; i++) {
            struct ent *e = &ents[i];
            unsigned char *want = mode == 1 ? e->new : e->old;

            if (!at(fd, e->addr, cur, e->n, 0))
                fail("cannot read", e->addr);
            if (same(cur, want, e->n))
                continue;
            if (!at(fd, e->addr, want, e->n, 1) || !at(fd, e->addr, cur, e->n, 0) || !same(cur, want, e->n))
                fail("write failed", e->addr);
            nbytes += e->n;
        }
        out(mode == 1 ? "applied, " : "reverted, ");
        outdec(nbytes);
        out(" bytes written\n");
    }
    close(fd);
    return nstock && npatched ? 1 : 0;
}
