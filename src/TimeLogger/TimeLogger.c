struct timeval {
    unsigned long tv_sec;
    long tv_usec;
};

void *malloc(unsigned size);
int gettimeofday(struct timeval *tv, void *tz);
int open(const char *path, int oflag, ...);
int write(int fd, const void *buf, unsigned n);
int close(int fd);
int sprintf(char *s, const char *format, ...);
unsigned strlen(const char *s);

#define O_WRONLY 1
#define _SLOG_INFO 5
#define _SLOG_TEXTBIT 0x8
#define _SLOG_SETCODE(ma, mi) ((ma) | ((mi) << 20))

unsigned long long getTimestamp(void);

int main(int argc, char *argv[])
{
    struct {
        int hdr[3];
        char text[1016];
    } msg;
    char *text = msg.text;
    char *name = "Timestamp";
    unsigned long long t;
    int fd;
    int severity = _SLOG_INFO;
    int major = 1;
    int minor = 1;

    t = getTimestamp();
    fd = open("/dev/slog", O_WRONLY);
    if (fd == -1) {
        return 1;
    }
    msg.hdr[0] = severity | _SLOG_TEXTBIT;
    msg.hdr[1] = _SLOG_SETCODE(major, minor);
    msg.hdr[2] = 0;
    if (argc == 2) {
        sprintf(text, "BENCHMARK: %s, %s: %llu  ", argv[1], name, t);
    } else {
        sprintf(text, "BENCHMARK: %s: %llu  ", name, t);
    }
    text[strlen(text) - 1] = '\0';
    write(fd, &msg, strlen(text) + 14);
    close(fd);
    return 0;
}

unsigned long long getTimestamp(void)
{
    struct timeval *tv;

    tv = malloc(sizeof(*tv));
    gettimeofday(tv, 0);
    return (unsigned long long)tv->tv_sec * 1000 + tv->tv_usec / 1000;
}
