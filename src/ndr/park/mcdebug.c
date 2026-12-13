int mcHash(int unused, const char *s, int n)
{
    int h = 0;
    int i;
    if (s == 0)
        return -1;
    for (i = 0; i < n; i++) {
        int c = *s++;
        h = c + (h << 6) + (h << 16) - h;
    }
    return h;
}

int mcCmdShowLevels()
{
    int n = 0;
    int i;
    for (i = 0; i < 256; i++) {
        if (mcLevels[i] != -1) {
            n++;
            multicoreLog(48, 2, "Console %c (%d) : set to %d", isprint(i) ? (char)i : '?', i, mcLevels[i]);
        }
    }
    if (n == 0)
        multicoreLog(48, 2, "All Consoles at default %d", mcDefaultLevel);
    return 0;
}

void mcAddCommand(const char *name, int (*fn)(), const char *help)
{
    struct McCommand *e;
    if (name == 0)
        return;
    if (strlen(name) >= 16) {
        multicoreLog(102, 1, "acline_set_function('%s') failed, prefix too long", name);
        return;
    }
    if (mcFindCommand(name, &e) != 2) {
        mcLockOut(2);
        if (mcCommandCount < 100) {
            e = &mcCommands[mcCommandCount];
            strcpy(e->name, name);
            e->fn = 0;
            mcCommandCount++;
        } else
            e = 0;
        mcUnlockOut(2);
    }
    if (e == 0) {
        multicoreLog(102, 1, "acline_set_function('%s') failed, no free entries", name);
        return;
    }
    if (fn != 0 && e->fn != 0 && e->fn != fn)
        multicoreLog(102, 1, "acline_set_function('%s'): change function from %08lX to %08lX", name, e->fn, fn);
    mcLockOut(2);
    e->fn = fn;
    e->help = help;
    mcUnlockOut(2);
}

int mcCmdHelp(const char *cmd)
{
    struct McCommand *e;
    int i;
    if (cmd != 0) {
        const char *p = cmd + 4;
        while (*p == ' ')
            p++;
        if (mcFindCommand(p, &e) == 1) {
            if (__builtin_expect(e->help == 0, 0))
                multicoreLog(48, 2, "acline cmd '%s' : %s", p, "No debug text");
            else
                multicoreLog(48, 2, "acline cmd '%s' : %s", p, e->help);
            return 0;
        }
        for (i = 0; i < mcCommandCount; i++) {
            if (&mcCommands[i] != 0 && mcCommands[i].fn != 0) {
                const char *h = mcCommands[i].help;
                if (h == 0)
                    h = "No debug text";
                multicoreLog(48, 2, "acline cmd '%s' : %s", mcCommands[i].name, h);
            }
        }
    }
    return 0;
}

extern char mcProcBuf[10] __asm__("d_0809d204");

const char *mcName(void)
{
    int n;
    if (mcProcName == 0) {
        n = snprintf(mcProcBuf, 10, "%d", getpid());
        if (n < 0) {
            char tmp[7] = "??????";
            mcConsoleLevel = 6;
            mcProcName = tmp;
        } else {
            mcProcName = mcProcBuf;
            if (n > 9)
                n = 9;
            mcConsoleLevel = n;
        }
    }
    return mcProcName;
}

extern int mcInputWarned[] __asm__("d_0809c7b4");
extern int mcReadOpenWarned __asm__("d_0809a42c");

int mcOpenChannel(char ch)
{
    char buf[120];
    int len = 19;
    int fd;
    int c = ch;
    const char *names[9] = { "/temic/1", "/navi/S", "/trace/0", "/st10/0", "/frame/0", "/temic/0", "/dsp/0",
                             "/custom/0", "/custom/1" };
    if (mcRootName == 0)
        memcpy(buf, "/hbsystem/multicore", len);
    else {
        if (mcRootLength == 0 || mcRootLength > 120) {
            if (mcInputWarned[ch] == 0) {
                slogf(10000, 4, "%s openInputFile Opened filename root too big %s len =  %d", mcName(), mcRootName,
                      mcRootLength);
                mcInputWarned[ch] = 1;
            }
            return -1;
        }
        memcpy(buf, mcRootName, mcRootLength);
        len = mcRootLength;
    }
    if (ch < 'R') {
        if (len + 8 > 120) {
            if (mcInputWarned[c] == 0) {
                slogf(10000, 4, "%s openInputFile Opened filename too long, len = %d", mcName(), len + 8);
                mcInputWarned[c] = 1;
            }
            return -1;
        }
        memcpy(buf + len, "/navi/", 7);
        if (!isprint(c))
            return -1;
        buf[len + 6] = c;
        buf[len + 7] = 0;
        fd = open(buf, O_RDWR | O_NONBLOCK | O_EXCL, 0);
    } else {
        const char *n;
        int l;
        if (ch > 'Z')
            return -1;
        n = names[c - 'R'];
        l = strlen(n) + 1;
        l += len;
        if (l > 120) {
            if (mcInputWarned[c] == 0) {
                slogf(10000, 4, "%s openInputFile Opened filename root too long len = %d", mcName(), l);
                mcInputWarned[c] = 1;
            }
            return -1;
        }
        memcpy(buf + len, n, strlen(n) + 1);
        fd = open(buf, O_RDWR | O_NONBLOCK | O_EXCL, 0);
    }
    if (fd == -1) {
        int e = errno;
        if (mcReadOpenWarned == 0) {
            slogf(10000, 4, "%s MultiConsole read open %s error %d", mcName(), buf, e);
            mcReadOpenWarned = 1;
        }
    } else
        slogf(10000, 4, "%s Opened %s for input fd %d", mcName(), buf, fd);
    return fd;
}

int consoleReadLine(char ch, char *buf, int n)
{
    int t = mcThread(0);
    int r;
    int *p;
    if (n <= 0 || buf == 0)
        return -1;
    p = &mcChannelFd[ch];
    if (*p == -1) {
        int fd = mcOpenChannel(ch);
        if (fd == -1)
            return -1;
        *p = fd;
        mcChannelPos[ch] = t;
    }
    if (mcChannelPos[ch] != t)
        return -1;
    r = read(mcChannelFd[ch], buf, n);
    if (r == -1) {
        if (errno == EAGAIN)
            return 0;
    }
    return r;
}

extern unsigned mcLastWrite __asm__("d_0809a43c");
extern int mcVecCount __asm__("d_0809a410");
extern int mcVecWarned __asm__("d_0809a440");
extern unsigned mcFlushPeriod __asm__("d_0809a418");
extern unsigned mcLastFlush __asm__("d_0809a414");
extern int mcVecBytes __asm__("d_0809a41c");
extern struct iovec mcVec[] __asm__("d_0809cbb4");
unsigned mcNow(void) __asm__("FUN_0806f120");

extern int mcOutFd __asm__("d_0809a420");
extern int mcWriteWarned __asm__("d_0809a438");
extern int mcWriteOpenWarned __asm__("d_0809a434");

void mcFlushAll(void)
{
    char path[64];
    int tries = 0;
    int ok;
    int r;
    mcLastFlush = mcNow();
    if (mcVecCount == 0)
        return;
    if (mcOutFd == -1) {
        const char *name = "/hbsystem/multicore/navi/multi";
        if (mcRootName != 0) {
            if (mcRootLength == 0 || mcRootLength + 12 > 64) {
                slogf(10000, 4, "%s writeQueuedOutput Opened filename root too big %s len =  %d", mcName(),
                      mcRootName, mcRootLength);
                ok = 0;
                goto opened;
            }
            memcpy(path, mcRootName, mcRootLength);
            memcpy(path + mcRootLength, "/navi/multi", 12);
            name = path;
        }
        mcOutFd = open(name, O_WRONLY | O_NONBLOCK, 0200);
        mcOpenCount++;
        if (mcOutFd == -1) {
            int e = errno;
            mcOpenErrors++;
            if (mcWriteOpenWarned == 0) {
                slogf(10000, 4, "%s MultiConsole write open %s error %d", mcName(), name, e);
                mcWriteOpenWarned = 1;
            }
            ok = 0;
        } else {
            slogf(10000, 4, "%s writeQueuedOutput Opened %s fd %d", mcName(), name, mcOutFd);
            mcWriteOpenWarned = 0;
            ok = 1;
        }
    opened:
        if (!ok) {
            mcReleaseBuffers();
            mcVecBytes = 0;
            mcVecCount = 0;
            mcWriteIgnored++;
            return;
        }
    }
    do {
        r = writev(mcOutFd, mcVec, mcVecCount);
        if (r != mcVecBytes) {
            int e = errno;
            if (mcWriteWarned == 0) {
                slogf(10000, 4, "%s writeQueuedOutput : writev error %d : wrote %d of %d", mcName(), e, r, mcVecBytes);
                mcWriteWarned = 1;
            }
            mcWriteErrors++;
            tries++;
        }
    } while (tries < 10 && mcOutFd != -1 && r != mcVecBytes);
    mcReleaseBuffers();
    mcVecCount = 0;
    mcVecBytes = 0;
    mcWriteCount++;
}

void mcAddWriteVector(struct McBuffer *b, unsigned n)
{
    char tmp[64];
    unsigned now;
    unsigned len;
    char *d;
    if (b != 0 && (int)n > 0) {
        now = mcNow();
        len = n;
        if (len > 63)
            len = 63;
        memcpy(tmp, b->data + 2, len);
        tmp[len] = 0;
        TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 2100, tmp);
        mcLockOut(0);
        mcLastWrite = now;
        b->state = 2;
        d = b->data;
        if (mcVecCount > 201) {
            if (mcVecWarned == 0) {
                slogf(10000, 4, "%s addWriteVector Vector overflow : RESIZE", mcName());
                mcVecWarned = 1;
            }
        } else {
            if (d == 0 || (int)n < 3 || n != d[1] + 2)
                mcBadVectors++;
            else {
                mcVec[mcVecCount].iov_base = d;
                mcVec[mcVecCount].iov_len = n;
                mcVecCount++;
                mcVecBytes += n;
            }
        }
        if (mcLastFlush + mcFlushPeriod < now || mcVecCount > 200)
            mcFlushAll();
        mcUnlockOut(0);
    }
}

int mcCmdSetLevel(const char *cmd)
{
    int ok = 0;
    char c;
    int l;
    if (cmd == 0)
        return 0;
    cmd += 9;
    while (*cmd == ' ')
        cmd++;
    c = *cmd;
    if (!isprint(c))
        return 0;
    cmd++;
    while (*cmd == ' ')
        cmd++;
    if (*cmd++ != ',')
        return 0;
    while (*cmd == ' ')
        cmd++;
    switch (*cmd++) {
    case '-':
        if (*cmd == '1') {
            mcLevels[c] = -1;
            ok = 1;
        }
        break;
    case '0':
        mcLevels[c] = 0;
        ok = 1;
        break;
    case '1':
        mcLevels[c] = 1;
        ok = 1;
        break;
    case '2':
        mcLevels[c] = 2;
        ok = 1;
        break;
    case '3':
        mcLevels[c] = 3;
        ok = 1;
        break;
    }
    l = mcLevels[c];
    if (l == -1)
        l = mcDefaultLevel;
    multicoreLog(48, 0, "setDbgLvl: %c %s actual dbglvl %d", c, ok ? "ok" : "failed", l);
    return 0;
}

extern unsigned long mcNoBuffer __asm__("d_0809a444");
extern unsigned long mcNoFreeFlushes __asm__("d_0809a448");
extern unsigned long mcNoFree __asm__("d_0809a44c");
extern int mcNoFreeWarned __asm__("d_0809a450");
char *mcGetBuffer(void) __asm__("FUN_0806e610");

char *mcGetBuffer(void)
{
    int i;
    int busy = 0;
    mcLockOut(1);
    for (i = 0; i < 100; i++) {
        switch (mcBuffers[i].state) {
        case 0:
            mcBuffers[i].state = 1;
            mcUnlockOut(1);
            mcBuffers[i].marker = 0x12345678;
            mcNoFreeWarned = 0;
            return &mcBuffers[i].data[2];
        case 2:
            busy = 1;
            break;
        case 1:
        case 3:
            break;
        default:
            mcBuffers[i].state = 3;
            slogf(10000, 4, "%s mi_getMulticoreBuffer invalid buffer[ %d ].state %d", mcName(), i,
                  mcBuffers[i].state);
            break;
        }
    }
    mcNoFree++;
    if (busy) {
        mcUnlock();
        mcNoFreeFlushes++;
    }
    for (i = 0; i < 100; i++)
        if (mcBuffers[i].state == 3)
            mcBuffers[i].state = 0;
    for (i = 0; i < 100; i++) {
        if (mcBuffers[i].state == 0) {
            mcBuffers[i].state = 1;
            mcUnlockOut(1);
            mcBuffers[i].marker = 0x12345678;
            mcNoFreeWarned = 0;
            return &mcBuffers[i].data[2];
        }
    }
    mcUnlockOut(1);
    if (mcNoFreeWarned == 0) {
        mcNoFreeWarned = 1;
        slogf(10000, 4, "%s mi_getMulticoreBuffer : no free buffers", mcName());
    }
    mcNoBuffer++;
    return 0;
}

void mcShowBuffers(void)
{
    int n = 0;
    int i;
    int j;
    multicoreLog(48, 2, "cppStats\n\n");
    multicoreLog(48, 2, "noFreeBuffers %lu", mcNoFree);
    multicoreLog(48, 2, "noFreeBuffersFlushes %lu", mcNoFreeFlushes);
    multicoreLog(48, 2, "noBufferAvailable %lu", mcNoBuffer);
    multicoreLog(48, 2, "printfStats\n\n");
    for (i = 0; i < 256; i++) {
        if (mcSentCount[i] != 0 || mcSentBytes[i] != 0) {
            n++;
            multicoreLog(48, 2, "Console %c (%3d) : %6lu sent %6lu bytes", isprint(i) ? (char)i : '?', i,
                         mcSentCount[i], mcSentBytes[i]);
        }
    }
    if (n == 0)
        multicoreLog(48, 2, "No Consoles active");
    for (j = 0; j <= 225; j++)
        if (mcLenHist[j] != 0)
            multicoreLog(48, 2, "outputBufferLengthHistogram[%d] = %lu", j, mcLenHist[j]);
}

#include <stdarg.h>
void mcPutV(char module, const char *fmt, va_list ap) __asm__("FUN_0806eb98");

void multicoreLog(char module, int level, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    if (mcEnabled(module, level) == 0)
        return;
    mcPutV(module, fmt, ap);
}

#include <stdio.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
unsigned mcNow(void) __asm__("FUN_0806f120");
void mcPutV(char module, const char *fmt, va_list ap) __asm__("FUN_0806eb98");

void mcPutV(char module, const char *fmt, va_list ap)
{
    char tmp[64];
    int len = 0;
    char *buf = mcGetBuffer();
    unsigned flags = mcModuleState[module];
    int room = 224;
    char *p = buf;
    int n;
    unsigned total;
    unsigned copy;
    if (buf == 0)
        return;
    if (flags & 1) {
        unsigned t = mcNow();
        n = snprintf(p, room, "%5.5lu.%03d ", t / 1000, t % 1000);
        len = 0;
        if (n != -1)
            len = n < room ? n : 0;
        p += len;
        room -= len;
    }
    if (flags & 2) {
        const char *name = mcName();
        int nl = mcConsole();
        if (name != 0 && nl > 0 && nl < room) {
            memcpy(p, name, nl);
            p[nl] = ' ';
            len += nl + 1;
            p += nl + 1;
            room -= nl + 1;
        }
    }
    if (flags & 4) {
        unsigned t = mcThread(0);
        if (t <= 9 && mcThreadNames[t] != 0)
            n = snprintf(p, room, "[%6s] ", mcThreadNames[t]);
        else
            n = snprintf(p, room, "[%.3d] ", t);
        if (n != -1)
            n = n < room ? n : 0;
        else
            n = 0;
        p += n;
        room -= n;
        len += n;
    }
    n = vsnprintf(p, room, fmt, ap);
    if (n == -1)
        n = 0;
    else if (n >= room) {
        n = snprintf(p, room, "DATA LOST %10s\n", fmt);
        if (n == -1)
            n = 0;
        else if (n >= room)
            n = room - 1;
    }
    total = len + n;
    if (room - n > 0 && p[n - 1] != '\n') {
        total++;
        p[n] = '\n';
    }
    copy = total;
    if (copy > 63)
        copy = 63;
    memcpy(tmp, p, copy);
    tmp[copy] = 0;
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 2100, tmp);
    mcLogBuffer(module, total, buf);
}
