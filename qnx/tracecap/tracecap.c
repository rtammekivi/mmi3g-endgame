int open(const char *path, int flags, ...);
int read(int fd, void *buf, unsigned n);
int write(int fd, const void *buf, unsigned n);
long lseek(int fd, long off, int whence);
int close(int fd);
unsigned sleep(unsigned s);
unsigned long strtoul(const char *s, char **end, int base);
int ftruncate(int fd, long len);
int socket(int domain, int type, int protocol);
int connect(int fd, const void *addr, unsigned len);

#define O_WRONLY 1
#define O_APPEND 0x8
#define O_CREAT 0x100
#define AF_INET 2
#define SOCK_STREAM 1
#define SEEK_SET 0

struct sin {
    unsigned char len;
    unsigned char family;
    unsigned char port[2];
    unsigned char addr[4];
    unsigned char zero[8];
};

static char buf[4096];

int main(int argc, char **argv)
{
    unsigned port = argc > 1 ? strtoul(argv[1], 0, 10) : 65242;
    const char *path = argc > 2 ? argv[2] : "/HBpersistence/a2dp/native.log";
    long max = argc > 3 ? (long)strtoul(argv[3], 0, 10) : 4L << 20;
    struct sin a;
    long size;
    int out, s, n, i;

    out = open(path, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (out < 0)
        return 1;
    size = lseek(out, 0, 2);
    for (i = 0; i < 8; i++)
        a.zero[i] = 0;
    a.len = sizeof(a);
    a.family = AF_INET;
    a.port[0] = port >> 8;
    a.port[1] = port & 0xff;
    a.addr[0] = 127;
    a.addr[1] = 0;
    a.addr[2] = 0;
    a.addr[3] = 1;
    for (;;) {
        s = socket(AF_INET, SOCK_STREAM, 0);
        if (s >= 0 && connect(s, &a, sizeof(a)) == 0) {
            while ((n = read(s, buf, sizeof(buf))) > 0) {
                if (size + n > max) {
                    ftruncate(out, 0);
                    lseek(out, 0, SEEK_SET);
                    size = 0;
                }
                write(out, buf, n);
                size += n;
            }
        }
        if (s >= 0)
            close(s);
        sleep(1);
    }
    return 0;
}
