int open(const char *path, int flags, ...);
int write(int fd, const void *buf, unsigned n);
int close(int fd);
int devctl(int fd, int dcmd, void *data, unsigned n, int *info);
int rename(const char *from, const char *to);
unsigned sleep(unsigned s);
int memcmp(const void *a, const void *b, unsigned n);

#define O_RDONLY 0
#define O_WRONLY 1
#define O_CREAT 0x100
#define O_TRUNC 0x200
#define FIELD 256

static const int dcmds[3] = {0x40010564, 0x40010565, 0x40010566};
static char field[FIELD];
static char cur[3 * FIELD], last[3 * FIELD];

static int collect(const char *dev)
{
    int fd, i, j, n = 0;

    fd = open(dev, O_RDONLY);
    if (fd < 0)
        return 0;
    for (i = 0; i < 3; i++) {
        field[0] = 0;
        if (devctl(fd, dcmds[i], field, FIELD, 0) != 0)
            field[0] = 0;
        field[FIELD - 1] = 0;
        for (j = 0; field[j]; j++)
            cur[n++] = field[j] == '\n' || field[j] == '\r' ? ' ' : field[j];
        cur[n++] = '\n';
    }
    close(fd);
    return n;
}

static void publish(const char *out, const char *tmp, int n)
{
    int fd = open(tmp, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd < 0)
        return;
    write(fd, cur, n);
    close(fd);
    rename(tmp, out);
}

int main(int argc, char **argv)
{
    const char *dev = argc > 1 ? argv[1] : "/dev/wms/player10";
    const char *out = argc > 2 ? argv[2] : "/tmp/btmeta";
    const char *tmp = argc > 3 ? argv[3] : "/tmp/btmeta.new";
    int n, len = -1;

    for (;;) {
        n = collect(dev);
        if (n != len || memcmp(cur, last, n) != 0) {
            publish(out, tmp, n);
            for (len = 0; len < n; len++)
                last[len] = cur[len];
        }
        sleep(2);
    }
    return 0;
}
