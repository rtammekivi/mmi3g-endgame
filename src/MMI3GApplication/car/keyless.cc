/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing */
#include "keyless.h"

extern "C" {
int open(const char *path, int flags, ...);
int write(int fd, const void *buf, unsigned n);
int close(int fd);
int access(const char *path, int mode);
long lseek(int fd, long off, int whence);
int snprintf(char *buf, unsigned n, const char *fmt, ...);
struct timespec {
    long tv_sec;
    long tv_nsec;
};
int clock_gettime(int id, struct timespec *ts);
}

enum { LOG_CAP = 0x10000 };

int keylessStart;

int startWithoutKey()
{
    return access("/HBpersistence/keyless_start", 0) == 0;
}

int stayOnWithoutKey()
{
    return access("/HBpersistence/keyless_stay", 0) == 0;
}

static void logLine(const char *text, int len)
{
    int fd = open("/HBpersistence/onoff.log", 01 | 010 | 0400, 0644);
    if (fd < 0)
        return;
    if (lseek(fd, 0, 2) < LOG_CAP)
        write(fd, text, len);
    close(fd);
}

static int logOn()
{
    return access("/HBpersistence/onofflog", 0) == 0;
}

static int stamp(char *out, int room)
{
    struct timespec up, now;
    clock_gettime(2, &up);
    clock_gettime(0, &now);
    return snprintf(out, room, "%ld.%03ld %ld ", up.tv_sec, up.tv_nsec / 1000000, now.tv_sec);
}

void onOffLogFrame(const unsigned char *d)
{
    enum { FRAME = 20, INDEX = 17 };
    static unsigned char last[FRAME];
    static int seen;
    int first = !seen;
    int changed = first;
    for (int i = 0; i < FRAME; i++) {
        if (i != INDEX && last[i] != d[i])
            changed = 1;
        last[i] = d[i];
    }
    seen = 1;
    if (!changed || !logOn())
        return;
    char line[200];
    int n = 0;
    if (first)
        n = snprintf(line, sizeof(line), "boot\n");
    n += stamp(line + n, sizeof(line) - n);
    n += snprintf(line + n, sizeof(line) - n, "ioc key=%d term=%d light=%d shutdown=%d raw=", d[1], d[2], d[3], d[4]);
    for (int i = 0; i < FRAME; i++)
        n += snprintf(line + n, sizeof(line) - n, "%02x", d[i]);
    line[n++] = '\n';
    logLine(line, n);
}

void onOffLogEvent(int event, int powerState, int lastOn)
{
    if (!logOn())
        return;
    char line[100];
    int n = stamp(line, sizeof(line));
    n += snprintf(line + n, sizeof(line) - n, "fsm event=%d power=%d laston=%d\n", event, powerState, lastOn);
    logLine(line, n);
}
