int open(const char *path, int flags, ...);
int read(int fd, void *buf, unsigned n);
int close(int fd);

int aa_weave(void *cap);

static int off;
static unsigned calls;

int aa_weave(void *cap)
{
    if (!(calls++ & 63)) {
        int fd = open("/fs/tmpfs/aa_vweave", 0);
        off = 0;
        if (fd >= 0) {
            char c;
            if (read(fd, &c, 1) == 1 && c == '0')
                off = 1;
            close(fd);
        }
    }
    return !off && *(char **)((char *)cap + 0x494) == (char *)cap + 0x444;
}
