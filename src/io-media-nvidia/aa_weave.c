int open(const char *path, int flags, ...);
int read(int fd, void *buf, unsigned n);
int close(int fd);

int aa_weave(void *cap);

int aa_vfshift = 0;

static int weave;
static int shift;
static unsigned calls;

static int read_int(const char *path)
{
    char b[8];
    int fd = open(path, 0);
    int n, i, v = 0, neg = 0;
    if (fd < 0)
        return 0;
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
        weave = read_int("/fs/tmpfs/aa_vweave") == 1;
        shift = read_int("/fs/tmpfs/aa_vfshift");
        if (shift > 3)
            shift = 3;
        if (shift < -3)
            shift = -3;
    }
    on = weave && *(char **)((char *)cap + 0x494) == (char *)cap + 0x444;
    aa_vfshift = on ? shift : 0;
    return on;
}
