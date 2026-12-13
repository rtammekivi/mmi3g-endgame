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
#include <pthread.h>
#include <sys/slog.h>

extern int mcChannelFd[] __asm__("d_080997ec");
extern int mcChannelPos[] __asm__("d_0809a00c");
extern const char *mcProcName __asm__("d_08099bec");
extern int mcModuleState[] __asm__("d_0809a454");

struct McBuffer {
    int state;
    char data[0xe8];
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

int consoleReadLine(int ch, char *buf, int n) __asm__("FUN_0806dc5c");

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
