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
}

struct CDDByteBuf {
    void *m_vptr;
    void *m_vptr2;
    char *m_block;
    int m_12;
    unsigned m_size;
    unsigned m_readPos;
};

struct CDDTimer {
    char m_0[16];
    void start(int ms, int count) __asm__("FUN_08094afc");
};

struct CDDPresCtrl {
    char m_0[0x80];
    int m_powerState;
    char m_84[0x198 - 0x84];
    char *m_model;
    char m_19c[0x21c - 0x19c];
    int m_mainState;
    int m_initState;
    char m_224[0x2da - 0x224];
    unsigned char m_numFreeElems;
    unsigned char m_numPendingElems;

    bool canSendToFBlock(bool fromQueue) __asm__("FUN_088bd6b4");
    void administrateTxBuffer() __asm__("FUN_088bca14");
};

void *hbNew(unsigned size) __asm__("FUN_0807e738");
void timerCtor(CDDTimer *timer, void *listener) __asm__("FUN_08094968");
void bufCtor(CDDByteBuf *buf) __asm__("FUN_0807dd08");
void bufDtor(CDDByteBuf *buf) __asm__("FUN_0807d524");
int bufWrite(CDDByteBuf *buf, const void *data, int len) __asm__("FUN_0807dbd0");
int logFuncSend(void *func, CDDByteBuf *buf, int opType) __asm__("FUN_08c6e1b0");
void logDevProcessMost(void *logDev, char *msg) __asm__("FUN_08c6f7a4");

void ddRawArm(CDDPresCtrl *ctrl) __asm__("ddRawArm");
void ddRawPoll(CDDPresCtrl *ctrl) __asm__("ddRawPoll");
void ddRawProcessMost(void *logDev, char *msg) __asm__("ddRawProcessMost");

CDDTimer *g_ddRawTimer __asm__("g_ddRawTimer");
static int g_ddRawLog;

static const char requestPath[] = "/tmp/ddraw.req";
static const char logPath[] = "/tmp/ddraw.log";
static const char switchPath[] = "/HBpersistence/ddraw";

static int hexDump(char *out, int room, const unsigned char *data, unsigned len)
{
    int n = 0;
    for (unsigned i = 0; i < len && n + 3 < room; i++)
        n += snprintf(out + n, room - n, "%02x", data[i]);
    return n;
}

static int logLine(const char *line, int len, int create)
{
    int fd = open(logPath, 01 | 010 | (create ? 0400 : 0), 0644);
    if (fd < 0)
        return 0;
    int room = lseek(fd, 0, 2) < 0x100000;
    if (room)
        write(fd, line, len);
    close(fd);
    return room;
}

void ddRawArm(CDDPresCtrl *ctrl)
{
    if (access(switchPath, 0))
        return;
    if (!g_ddRawTimer) {
        CDDTimer *timer = (CDDTimer *)hbNew(sizeof(CDDTimer));
        if (!timer)
            return;
        timerCtor(timer, (char *)ctrl + 0x148);
        g_ddRawTimer = timer;
    }
    g_ddRawTimer->start(500, -1);
}

void ddRawPoll(CDDPresCtrl *ctrl)
{
    char text[400];
    char line[700];
    unsigned char data[128];
    int fd = open(requestPath, 0);
    if (fd < 0)
        return;
    int got = read(fd, text, sizeof(text) - 1);
    close(fd);
    if (got <= 0)
        return;
    unlink(requestPath);
    text[got] = 0;
    g_ddRawLog = 1;

    char *p = text;
    char *end;
    unsigned fid = strtoul(p, &end, 16);
    int bad = end == p;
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
    int n = snprintf(line, sizeof(line), "%ld tx fid=%03x op=%x len=%u data=", time(0), fid, op, len);
    n += hexDump(line + n, sizeof(line) - n - 80, data, len);
    if (bad || fid > 0xfff || op > 0xf) {
        n += snprintf(line + n, sizeof(line) - n, " not sent: bad request\n");
    } else if (ctrl->m_mainState != 4 || ctrl->m_powerState != 2) {
        n += snprintf(line + n, sizeof(line) - n, " not sent: main=%d init=%d power=%d\n", ctrl->m_mainState,
                      ctrl->m_initState, ctrl->m_powerState);
    } else if (!ctrl->canSendToFBlock(false)) {
        n += snprintf(line + n, sizeof(line) - n, " not sent: tx buffer free=%u pending=%u\n", ctrl->m_numFreeElems,
                      ctrl->m_numPendingElems);
    } else {
        ctrl->administrateTxBuffer();
        char *func = ctrl->m_model + 0x181c;
        unsigned short *funcId = (unsigned short *)(func + 24);
        unsigned short stockId = *funcId;
        CDDByteBuf buf;
        bufCtor(&buf);
        if (len)
            bufWrite(&buf, data, len);
        *funcId = fid;
        int sent = logFuncSend(func, &buf, op);
        *funcId = stockId;
        bufDtor(&buf);
        n += snprintf(line + n, sizeof(line) - n, " sent=%d free=%u pending=%u\n", sent, ctrl->m_numFreeElems,
                      ctrl->m_numPendingElems);
    }
    logLine(line, n, 1);
}

static void __attribute__((noinline)) logReceived(const char *msg)
{
    char line[700];
    const unsigned char *h = (const unsigned char *)msg + 40;
    const CDDByteBuf *buf = (const CDDByteBuf *)(msg + 52);
    int n = snprintf(line, sizeof(line), "%ld rx fid=%03x op=%x kind=%d/%d hdr=", time(0), h[4] << 8 | h[5], h[6],
                     *(int *)(msg + 76), *(int *)(msg + 80));
    n += hexDump(line + n, sizeof(line) - n - 300, h, 12);
    n += snprintf(line + n, sizeof(line) - n, " len=%u data=", buf->m_size);
    if (buf->m_block && buf->m_size <= 0x1000)
        n += hexDump(line + n, sizeof(line) - n - 2, (const unsigned char *)buf->m_block + 8,
                     buf->m_size > 128 ? 128 : buf->m_size);
    line[n++] = '\n';
    if (!logLine(line, n, 0))
        g_ddRawLog = 0;
}

void ddRawProcessMost(void *logDev, char *msg)
{
    if (g_ddRawLog)
        logReceived(msg);
    logDevProcessMost(logDev, msg);
}
