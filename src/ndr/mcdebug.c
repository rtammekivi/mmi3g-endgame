/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-rerun-cse-after-loop -funswitch-loops -fweb */
extern const char *mcRootName __asm__("d_08099bf0");
extern unsigned mcRootLength __asm__("d_0809a40c");
extern int mcDefaultLevel __asm__("d_0809a428");
extern int mcLevels[] __asm__("d_08099c0c");
extern int mcConsoleLevel __asm__("d_0809a424");

const char *mcRoot(void) __asm__("FUN_0806d77c");
unsigned mcRootLen(void) __asm__("FUN_0806d794");
int mcDefault(void) __asm__("FUN_0806d7ac");
int mcLevel(char module) __asm__("FUN_0806d7c4");
int mcEnabled(char module, int level) __asm__("FUN_0806d7f4");
int mcSetLevel(char module, int level) __asm__("FUN_0806d82c");
int mcConsole(void) __asm__("FUN_0806d958");

const char *mcRoot(void)
{
    return mcRootName;
}

unsigned mcRootLen(void)
{
    return mcRootLength;
}

int mcDefault(void)
{
    return mcDefaultLevel;
}

int mcLevel(char module)
{
    int l = mcLevels[module];
    if (l == -1)
        return mcDefaultLevel;
    return l;
}

int mcEnabled(char module, int level)
{
    int l = mcLevels[module];
    if (l == -1)
        l = mcDefaultLevel;
    return l >= level;
}

int mcSetLevel(char module, int level)
{
    if (level < -1 || level > 3)
        return 0;
    mcLevels[module] = level;
    return 1;
}

int mcConsole(void)
{
    return mcConsoleLevel;
}

#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <sys/slog.h>

extern int mcChannelFd[] __asm__("d_080997ec");
extern int mcChannelPos[] __asm__("d_0809a00c");
extern const char *mcProcName __asm__("d_08099bec");
extern int mcModuleState[] __asm__("d_0809a454");

struct McBuffer {
    int state;
    char data[0xe4];
    unsigned marker;
};
extern struct McBuffer mcBuffers[100] __asm__("d_0809d210");

const char *mcName(void) __asm__("FUN_0806d858");
void multicoreLog(int module, int kind, const char *fmt, ...) __asm__("FUN_0806ee38");
void mcLockOut(int x) __asm__("FUN_0806ef70");
void mcFlushAll(void) __asm__("FUN_0806de34");
void mcUnlockOut(int x) __asm__("FUN_0806f088");
void mcPut(char module, const char *s) __asm__("FUN_0806eb98");

int mcHash(int unused, const char *s, int n) __asm__("FUN_0806d390");
int mcSetDefault(unsigned level) __asm__("FUN_0806d904");
void mcCloseChannel(char ch) __asm__("FUN_0806dd18");
void mcUnlock(void) __asm__("FUN_0806e200");
int mcShowNames(void) __asm__("FUN_0806e508");
int mcFlush(void) __asm__("FUN_0806e558");
void mcShowSizes(void) __asm__("FUN_0806eb30");
void mcSetState(char module, int v) __asm__("FUN_0806eed0");
int mcThread(int tid) __asm__("FUN_0806eeec");
void mcReleaseBuffers(void) __asm__("FUN_0806e9cc");
void mcWrite(char module, int level, const char *s) __asm__("FUN_0806edf4");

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

int mcSetDefault(unsigned level)
{
    if (level > 3)
        return 0;
    mcDefaultLevel = level;
    slogf(10000, 4, "%s change debug level to %d", mcName(), level);
    return 1;
}

void mcCloseChannel(char ch)
{
    if (mcChannelFd[ch] != -1) {
        close(mcChannelFd[ch]);
        mcChannelFd[ch] = -1;
        mcChannelPos[ch] = -1;
    }
}

void mcUnlock(void)
{
    mcLockOut(0);
    mcFlushAll();
    mcUnlockOut(0);
}

int mcShowNames(void)
{
    multicoreLog(48, 2, "multiFilename %s, processName %s", mcRootName ? mcRootName : "NULL",
                 mcProcName ? mcProcName : "NULL");
    mcShowSizes();
    return 0;
}

int mcFlush(void)
{
    multicoreLog(48, 2, "Flush output buffer");
    mcUnlock();
    return 0;
}

void mcShowSizes(void)
{
    multicoreLog(48, 2, "MI_CPP_SUPPORT_MAX_BUFFERS = %d", 100);
    multicoreLog(48, 2, "MI_MULTICORE_BUFFER_SIZE   = %d", 0xe0);
}

void mcSetState(char module, int v)
{
    mcModuleState[module] = v;
}

int mcThread(int tid)
{
    if (tid == 0)
        return pthread_self();
    return tid;
}

void mcReleaseBuffers(void)
{
    int i;
    for (i = 0; i < 100; i++)
        if (mcBuffers[i].state == 2)
            mcBuffers[i].state = 0;
}

void mcWrite(char module, int level, const char *s)
{
    if (mcEnabled(module, level) && s != 0)
        mcPut(module, s);
}

extern const char *mcThreadNames[10] __asm__("d_080a39c8");
extern pthread_mutex_t mcMutex0 __asm__("d_0809a854");
extern pthread_mutex_t mcMutex1 __asm__("d_0809a864");
extern pthread_mutex_t mcMutex2 __asm__("d_0809a85c");
extern pthread_mutex_t mcMutexDefault __asm__("d_080a39f4");

int mcOpenChannel(char ch) __asm__("FUN_0806d970");
int mcChannel(char ch) __asm__("FUN_0806dbf0");
void mcThreadName(const char *name) __asm__("FUN_0806eb68");
pthread_mutex_t *mcMutex(unsigned which) __asm__("FUN_0806ef10");

int mcChannel(char ch)
{
    int *p = &mcChannelFd[ch];
    if (*p == -1) {
        int t = mcThread(0);
        *p = mcOpenChannel(ch);
        mcChannelPos[ch] = t;
    }
    return *p;
}

void mcThreadName(const char *name)
{
    unsigned t = mcThread(0);
    if (t <= 9)
        mcThreadNames[t] = name;
}

pthread_mutex_t *mcMutex(unsigned which)
{
    switch (which) {
    case 0:
        return &mcMutex0;
    case 1:
        return &mcMutex1;
    case 2:
        return &mcMutex2;
    }
    slogf(10000, 4, "%s getMutex %d : unknown lock", mcName(), which);
    return &mcMutexDefault;
}

#include <errno.h>

extern int mcCommandsAdded __asm__("d_0809a430");
void mcAddCommand(const char *name, int (*fn)(), const char *help) __asm__("FUN_0806d4a4");
int mcCmdSetLevel() __asm__("FUN_0806e22c");
int mcCmdShowLevels() __asm__("FUN_0806e34c");
int mcCmdStats() __asm__("FUN_0806e46c");
int mcCmdInputFiles() __asm__("FUN_0806e3ec");
int mcCmdInput(const char *cmd) __asm__("FUN_0806e584");
void mcAddCommands(void) __asm__("FUN_0806dd60");

void mcAddCommands(void)
{
    if (mcCommandsAdded != 0)
        return;
    mcAddCommand("setdbglvl", mcCmdSetLevel, "set console specific debug level");
    mcAddCommand("showdbglvl", mcCmdShowLevels, "print console specific debug levels");
    mcAddCommand("Cout-stats", mcCmdStats, "print console statistics");
    mcAddCommand("Config", mcShowNames, "Multicore API configuration");
    mcAddCommand("Cin-files", mcCmdInputFiles, "print consoles open for input");
    mcAddCommand("flush", mcFlush, "flush output buffers");
    mcAddCommand("input", mcCmdInput, "read input from console file ");
    mcCommandsAdded = 1;
}

void mcUnlockOut(int which)
{
    int r = pthread_mutex_unlock(mcMutex(which));
    switch (r) {
    case 0:
        return;
    case EPERM:
        slogf(10000, 4, "%s miInternal_Unlock EPERM error", mcName());
        return;
    case EINVAL:
        slogf(10000, 4, "%s miInternal_Unlock EINVAL error", mcName());
        return;
    }
    slogf(10000, 4, "%s miInternal_Unlock %d error", mcName(), r);
}

extern unsigned long mcOpenCount __asm__("d_08099c08");
extern unsigned long mcWriteCount __asm__("d_08099c04");
extern unsigned long mcOpenErrors __asm__("d_08099c00");
extern unsigned long mcWriteErrors __asm__("d_08099bfc");
extern unsigned long mcWriteIgnored __asm__("d_08099bf8");
extern unsigned long mcBadVectors __asm__("d_08099bf4");
void mcShowBuffers(void) __asm__("FUN_0806ea04");

int mcCmdStats()
{
    multicoreLog(48, 2, "blockBuffer_OpenCount %lu", mcOpenCount);
    multicoreLog(48, 2, "blockBuffer_WriteCount %lu", mcWriteCount);
    multicoreLog(48, 2, "blockBuffer_openErrors %lu", mcOpenErrors);
    multicoreLog(48, 2, "blockBuffer_writeErrors %lu", mcWriteErrors);
    multicoreLog(48, 2, "blockBuffer_WriteIgnoredCount %lu", mcWriteIgnored);
    multicoreLog(48, 2, "badWriteVectorEntries %lu", mcBadVectors);
    mcShowBuffers();
    return 0;
}

int mcCmdInputFiles()
{
    int n = 0;
    int i;
    for (i = 0; i < 256; i++) {
        if (mcChannelFd[i] != -1) {
            n++;
            multicoreLog(48, 2, "Console %d : input file %d", i, mcChannelFd[i]);
        }
    }
    if (n == 0)
        multicoreLog(48, 2, "No Consoles open for input");
    return 0;
}

#include <ctype.h>

int consoleReadLine(char ch, char *buf, int n) __asm__("FUN_0806dc5c");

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
    if (r == -1 && errno == EAGAIN)
        r = 0;
    return r;
}

int mcCmdInput(const char *cmd)
{
    char buf[1024];
    char c;
    int n;
    if (cmd == 0)
        return 0;
    cmd += 5;
    while (*cmd == ' ')
        cmd++;
    c = *cmd;
    if (!isprint(c))
        return 0;
    n = consoleReadLine(c, buf, 1024);
    multicoreLog(48, 2, "input from console %c, read %d of %d", c, n, 1024);
    return 0;
}

#include <string.h>

struct McCommand {
    char name[16];
    int (*fn)();
    const char *help;
};
extern short mcCommandCount __asm__("d_080997dc");
extern struct McCommand mcCommands[100] __asm__("d_0809be54");
int mcFindCommand(const char *name, struct McCommand **out) __asm__("FUN_0806d3c8");

int mcFindCommand(const char *name, struct McCommand **out)
{
    short i;
    int best;
    if (out == 0 || name == 0)
        return 0;
    *out = 0;
    best = 0;
    for (i = 0; i < mcCommandCount; i++) {
        struct McCommand *e = &mcCommands[i];
        short len;
        if (stricmp(e->name, name) == 0) {
            *out = e;
            return 2;
        }
        len = strlen(e->name);
        if (len > best && strnicmp(e->name, name, len) == 0) {
            *out = e;
            best = len;
        }
    }
    if (*out != 0)
        return 1;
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
        if (mcCommandCount >= 100)
            e = 0;
        else {
            e = &mcCommands[mcCommandCount];
            strcpy(e->name, name);
            e->fn = 0;
            mcCommandCount++;
        }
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

extern int mcHelpAdded __asm__("d_080997e4");
extern const char *(*mcCurrentCommand)() __asm__("d_080997e0");
const char *mcExecCommand(const char *line, char key) __asm__("FUN_0806d5bc");
int mcCmdHelp(const char *cmd) __asm__("FUN_0806d69c");

int mcCmdHelp(const char *cmd)
{
    struct McCommand *e;
    int i;
    if (cmd != 0) {
        const char *p = cmd + 4;
        while (*p == ' ')
            p++;
        if (mcFindCommand(p, &e) == 1) {
            const char *h = e->help;
            if (h == 0)
                h = "No debug text";
            multicoreLog(48, 2, "acline cmd '%s' : %s", p, h);
        } else {
            for (i = 0; i < mcCommandCount; i++) {
                if (&mcCommands[i] != 0 && mcCommands[i].fn != 0) {
                    const char *h = mcCommands[i].help;
                    if (h == 0)
                        h = "No debug text";
                    multicoreLog(48, 2, "acline cmd '%s' : %s", mcCommands[i].name, h);
                }
            }
        }
    }
    return 0;
}

const char *mcExecCommand(const char *line, char key)
{
    struct McCommand *e;
    if (mcHelpAdded == 0) {
        mcAddCommand("help", mcCmdHelp, "help for specified, or all acline commands");
        mcHelpAdded = 1;
    }
    if (line != 0) {
        int (*fn)() = 0;
        mcLockOut(2);
        if (mcFindCommand(line, &e) == 0)
            multicoreLog(102, 2, "unknown acline cmd '%s'", line);
        else {
            fn = e->fn;
            if (fn == 0)
                multicoreLog(102, 2, "acline cmd '%s' (prefix '%s') removed", line, e->name);
        }
        mcUnlockOut(2);
        mcCurrentCommand = (const char *(*)())fn;
    }
    if (mcCurrentCommand == 0)
        return "ERROR : No acline command found";
    return mcCurrentCommand(line, key);
}

void mcLockOut(int which)
{
    pthread_mutex_t *m = mcMutex(which);
    int i = 0;
    int r;
    do {
        r = pthread_mutex_lock(m);
        switch (r) {
        case 0:
            return;
        case EAGAIN:
            if (i++ % 10 == 0)
                slogf(10000, 4, "%s miInternal_Lock EAGAIN error", mcName());
            delay(10);
            break;
        case EDEADLK:
            slogf(10000, 4, "%s miInternal_Lock EDEADLK error", mcName());
            return;
        case EINVAL:
            slogf(10000, 4, "%s miInternal_Lock EINVAL error", mcName());
            return;
        default:
            slogf(10000, 4, "miInternal_Lock %d error", r);
            return;
        }
    } while (r == EAGAIN);
}

int mcBufferIdx(char *p) __asm__("FUN_0806e7bc");
int mcBufferIdx(char *p)
{
    int off = p - (char *)mcBuffers;
    int idx = off / (int)sizeof(struct McBuffer);
    if (idx < 0 || idx >= 100) {
        slogf(10000, 4, "%s miInternal_getBufferIdx : invalid buffer ptr %p, offset %d, idx %d", mcName(), p, off,
              idx);
        return -1;
    }
    if (&mcBuffers[idx].data[2] != p) {
        slogf(10000, 4,
              "%s miInternal_getBufferIdx : invalid buffer ptr %p != &outputBuffers[ %d ].buffer[ DATA_IDX ] %p (@ %p))",
              mcName(), p, idx, &mcBuffers[idx].data[2], &mcBuffers[idx]);
        return -1;
    }
    return idx;
}

extern unsigned long mcLenHist[] __asm__("d_080a2e40");
extern unsigned long mcCppStats[3] __asm__("d_080a31bc");
extern unsigned long mcSentCount[] __asm__("d_080a31c8");
extern unsigned long mcSentBytes[] __asm__("d_080a35c8");
void mcAddWriteVector(struct McBuffer *b, unsigned n) __asm__("FUN_0806e05c");
int mcLogBuffer(char module, unsigned char len, char *p) __asm__("FUN_0806e880");

int mcLogBuffer(char module, unsigned char len, char *p)
{
    int idx = mcBufferIdx(p);
    struct McBuffer *b;
    unsigned *m;
    if (idx < 0) {
        slogf(10000, 4, "%s mi_multicoreLogBuffer : invalid buffer ptr %p", mcName(), p);
        return 0;
    }
    b = &mcBuffers[idx];
    if (b->state != 1) {
        slogf(10000, 4, "%s mi_multicoreLogBuffer : buffer %d not BUSY but %d", mcName(), idx, b->state);
        return 0;
    }
    m = &b->marker;
    if (*m != 0x12345678)
        slogf(10000, 4, "%s mi_multicoreLogBuffer : possible buffer overrun End marker %x", mcName(), *m);
    if (len <= 224)
        mcLenHist[len]++;
    else
        mcCppStats[2]++;
    if (len == 0) {
        mcBuffers[idx].state = 0;
        return 1;
    }
    mcBuffers[idx].data[0] = module;
    mcBuffers[idx].data[1] = len;
    mcSentCount[module]++;
    mcSentBytes[module] += len;
    mcAddWriteVector(&mcBuffers[idx], len + 2);
    return 1;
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

int mcCmdShowLevels()
{
    int n = 0;
    int i;
    for (i = 0; i < 256; i++) {
        if (mcLevels[i] != -1) {
            char c = isprint(i) ? (char)i : '?';
            n++;
            multicoreLog(48, 2, "Console %c (%d) : set to %d", c, i, mcLevels[i]);
        }
    }
    if (n == 0)
        multicoreLog(48, 2, "All Consoles at default %d", mcDefaultLevel);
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
            char c = isprint(i) ? (char)i : '?';
            n++;
            multicoreLog(48, 2, "Console %c (%3d) : %6lu sent %6lu bytes", c, i, mcSentCount[i], mcSentBytes[i]);
        }
    }
    if (n == 0)
        multicoreLog(48, 2, "No Consoles active");
    for (j = 0; j <= 225; j++)
        if (mcLenHist[j] != 0)
            multicoreLog(48, 2, "outputBufferLengthHistogram[%d] = %lu", j, mcLenHist[j]);
}


#include <sys/neutrino.h>
#include <sys/syspage.h>

extern struct qtime_entry *mcQtime __asm__("d_080a39fc");
unsigned mcNow(void) __asm__("FUN_0806f120");

unsigned mcNow(void)
{
    struct qtime_entry *q = mcQtime;
    long long ns;
    long long t;
    if (q == 0) {
        mcQtime = SYSPAGE_ENTRY(qtime);
        q = mcQtime;
    }
    do
        ns = q->nsec;
    while (ns != q->nsec);
    if (q->nsec_inc != 0)
        if (ns != -1)
            return ns / 1000000;
    if (ClockTime_r(CLOCK_MONOTONIC, 0, (unsigned long long *)&t) != 0)
        return 0;
    return t / 1000000;
}

extern char mcProcBuf[10] __asm__("d_0809d204");

const char *mcName(void)
{
    int n;
    if (mcProcName == 0) {
        n = snprintf(mcProcBuf, 10, "%d", getpid());
        if (n < 0) {
            const char tmp[7] = "??????";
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
