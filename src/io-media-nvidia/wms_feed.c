int open(const char *path, int flags, ...);
int devctl(int fd, int dcmd, void *data, int size, int *info);
int close(int fd);
int strnicmp(const char *a, const char *b, unsigned n);
unsigned strlen(const char *s);
char *strcpy(char *d, const char *s);
int sprintf(char *s, const char *fmt, ...);
void iom_dbg_line(const char *line, int len);

int wms_feed_url(const char *url, char *out)
{
    char dev[128];
    char line[160];
    unsigned n;
    int fd;
    int r;

    out[0] = 0;
    if (!strnicmp(url, "wms:", 4))
        url += 4;
    n = strlen(url);
    if (n == 0 || n >= sizeof dev)
        return 0;
    strcpy(dev, url);
    while (n > 1 && dev[n - 1] == '/')
        dev[--n] = 0;
    if ((fd = open(dev, 0)) == -1)
        return 0;
    r = devctl(fd, 0x40500530, out, 80, 0);
    close(fd);
    if (r != 0 || out[0] == 0) {
        out[0] = 0;
        return 0;
    }
    out[79] = 0;
    iom_dbg_line(line, sprintf(line, "feed %s plays %s\n", dev, out));
    return 1;
}
