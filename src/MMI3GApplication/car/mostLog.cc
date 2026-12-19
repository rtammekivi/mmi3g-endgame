/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
int open(const char *path, int flags, ...);
int read(int fd, void *buf, unsigned n);
int write(int fd, const void *buf, unsigned n);
int close(int fd);
int unlink(const char *path);
int access(const char *path, int mode);
long lseek(int fd, long off, int whence);
int snprintf(char *buf, unsigned n, const char *fmt, ...);
unsigned long strtoul(const char *s, char **end, int base);
long time(long *t);
struct timespec {
    long tv_sec;
    long tv_nsec;
};
int clock_gettime(int id, struct timespec *ts);
}

struct CMLByteBuf {
    void *m_vptr;
    void *m_vptr2;
    char *m_block;
    int m_12;
    unsigned m_size;
    unsigned m_readPos;
};

struct CMLFuncEntry {
    unsigned short m_fid;
    void *m_func;
};

void bufCtor(CMLByteBuf *buf) __asm__("FUN_0807dd08");
void bufDtor(CMLByteBuf *buf) __asm__("FUN_0807d524");
int bufWrite(CMLByteBuf *buf, const void *data, int len) __asm__("FUN_0807dbd0");
int logFuncSend(void *func, CMLByteBuf *buf, int opType) __asm__("FUN_08c6e1b0");
void logDevProcessMost(void *logDev, char *msg) __asm__("FUN_08c6f7a4");
CMLFuncEntry *funcAt(void *map, int index) __asm__("FUN_08c6e7f0");

void mostLogProcessMost(void *logDev, char *msg) __asm__("mostLogProcessMost");

static const char switchPath[] = "/HBpersistence/mostlog";
static const char logPath[] = "/tmp/mostlog.log";
static const char requestPath[] = "/tmp/mostlog.req";

enum { MAX_DEVS = 48, MAX_FILTER = 32, LOG_CAP = 0x400000 };

static int g_state;
static int g_filterCount;
static unsigned char g_filter[MAX_FILTER];
static int g_devCount;
static unsigned short g_devKey[MAX_DEVS];
static void *g_devPtr[MAX_DEVS];
static long g_lastPoll;

static int stamp(char *out, int room)
{
    struct timespec ts;
    clock_gettime(0, &ts);
    return snprintf(out, room, "%ld.%03ld ", ts.tv_sec, ts.tv_nsec / 1000000);
}

static int hexDump(char *out, int room, const unsigned char *data, unsigned len)
{
    int n = 0;
    for (unsigned i = 0; i < len && n + 3 < room; i++)
        n += snprintf(out + n, room - n, "%02x", data[i]);
    return n;
}

static void logLine(const char *line, int len)
{
    int fd = open(logPath, 01 | 010, 0644);
    if (fd < 0) {
        g_state = 2;
        return;
    }
    if (lseek(fd, 0, 2) < LOG_CAP)
        write(fd, line, len);
    else
        g_state = 2;
    close(fd);
}

static int funcCount(void *logDev)
{
    return *(int *)((char *)logDev + 32);
}

static void enable()
{
    g_state = 2;
    int fd = open(switchPath, 0);
    if (fd < 0)
        return;
    char text[200];
    int got = read(fd, text, sizeof(text) - 1);
    close(fd);
    if (got < 0)
        got = 0;
    text[got] = 0;
    char *p = text;
    char *end;
    while (g_filterCount < MAX_FILTER) {
        unsigned v = strtoul(p, &end, 16);
        if (end == p)
            break;
        g_filter[g_filterCount++] = v;
        p = end;
    }
    fd = open(logPath, 01 | 010 | 0400 | 01000, 0644);
    if (fd < 0)
        return;
    close(fd);
    g_state = 1;
}

static int wanted(unsigned fblock)
{
    if (!g_filterCount)
        return 1;
    for (int i = 0; i < g_filterCount; i++)
        if (g_filter[i] == fblock)
            return 1;
    return 0;
}

static void noteDevice(void *logDev, unsigned key)
{
    for (int i = 0; i < g_devCount; i++)
        if (g_devPtr[i] == logDev)
            return;
    if (g_devCount >= MAX_DEVS)
        return;
    g_devKey[g_devCount] = key;
    g_devPtr[g_devCount++] = logDev;

    char line[1200];
    int n = stamp(line, sizeof(line));
    int count = funcCount(logDev);
    n += snprintf(line + n, sizeof(line) - n, "dev %p vt=%08x fblock=%02x inst=%02x funcs=%d:", logDev,
                  *(unsigned *)logDev, key >> 8, key & 0xff, count);
    for (int i = 0; i < count && n + 8 < (int)sizeof(line) - 2; i++)
        n += snprintf(line + n, sizeof(line) - n, " %03x", funcAt((char *)logDev + 32, i)->m_fid);
    line[n++] = '\n';
    logLine(line, n);
}

static void sendRequest(char *text)
{
    char line[700];
    unsigned char data[128];
    char *p = text;
    char *end;
    unsigned fblock = strtoul(p, &end, 16);
    int bad = end == p;
    p = end;
    unsigned fid = strtoul(p, &end, 16);
    bad |= end == p;
    p = end;
    unsigned op = strtoul(p, &end, 16);
    bad |= end == p;
    p = end;
    unsigned len = 0;
    while (!bad && *p && *p != '\n') {
        if (*p == ' ' || *p == '\r') {
            p++;
            continue;
        }
        char pair[3];
        pair[0] = p[0];
        pair[1] = p[1];
        pair[2] = 0;
        unsigned v = strtoul(pair, &end, 16);
        if (end != pair + 2 || len >= sizeof(data))
            bad = 1;
        else
            data[len++] = v;
        p += 2;
    }
    int n = stamp(line, sizeof(line));
    n += snprintf(line + n, sizeof(line) - n, "tx fblock=%02x fid=%03x op=%x len=%u data=", fblock, fid, op, len);
    n += hexDump(line + n, sizeof(line) - n - 80, data, len);

    void *logDev = 0;
    for (int i = 0; i < g_devCount; i++)
        if ((g_devKey[i] >> 8) == fblock) {
            logDev = g_devPtr[i];
            break;
        }
    if (bad || fid > 0xfff || op > 0xf) {
        n += snprintf(line + n, sizeof(line) - n, " not sent: bad request\n");
    } else if (!logDev || funcCount(logDev) <= 0) {
        n += snprintf(line + n, sizeof(line) - n, " not sent: no device seen for this fblock\n");
    } else {
        void *func = funcAt((char *)logDev + 32, 0)->m_func;
        unsigned short *funcId = (unsigned short *)((char *)func + 24);
        unsigned short stockId = *funcId;
        CMLByteBuf buf;
        bufCtor(&buf);
        if (len)
            bufWrite(&buf, data, len);
        *funcId = fid;
        int sent = logFuncSend(func, &buf, op);
        *funcId = stockId;
        bufDtor(&buf);
        n += snprintf(line + n, sizeof(line) - n, " dev=%p sent=%d\n", logDev, sent);
    }
    logLine(line, n);
}

static void pollRequests()
{
    long now = time(0);
    if (now == g_lastPoll)
        return;
    g_lastPoll = now;
    char text[1024];
    int fd = open(requestPath, 0);
    if (fd < 0)
        return;
    int got = read(fd, text, sizeof(text) - 1);
    close(fd);
    unlink(requestPath);
    if (got <= 0)
        return;
    text[got] = 0;
    char *p = text;
    while (*p) {
        char *eol = p;
        while (*eol && *eol != '\n')
            eol++;
        int last = !*eol;
        *eol = 0;
        if (eol != p)
            sendRequest(p);
        if (last)
            break;
        p = eol + 1;
    }
}

static void __attribute__((noinline)) logReceived(void *logDev, const char *msg)
{
    const unsigned char *h = (const unsigned char *)msg + 40;
    unsigned key = h[2] << 8 | h[3];
    noteDevice(logDev, key);
    pollRequests();
    if (g_state != 1 || !wanted(h[2]))
        return;

    char line[900];
    const CMLByteBuf *buf = (const CMLByteBuf *)(msg + 52);
    int n = stamp(line, sizeof(line));
    n += snprintf(line + n, sizeof(line) - n, "rx fblock=%02x inst=%02x fid=%03x op=%x kind=%d/%d hdr=", h[2], h[3],
                  h[4] << 8 | h[5], h[6], *(int *)(msg + 76), *(int *)(msg + 80));
    n += hexDump(line + n, sizeof(line) - n - 600, h, 12);
    n += snprintf(line + n, sizeof(line) - n, " len=%u data=", buf->m_size);
    if (buf->m_block && buf->m_size <= 0x10000)
        n += hexDump(line + n, sizeof(line) - n - 2, (const unsigned char *)buf->m_block + 8,
                     buf->m_size > 256 ? 256 : buf->m_size);
    line[n++] = '\n';
    logLine(line, n);
}

void mostLogProcessMost(void *logDev, char *msg)
{
    if (!g_state)
        enable();
    if (g_state == 1)
        logReceived(logDev, msg);
    logDevProcessMost(logDev, msg);
}
