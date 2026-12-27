/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc strncpy=0x0804b1ac strncat=0x0804b52c snprintf=0x080492f0 slogf=0x0804b660 abort=0x0804a294 open=0x0804cc5c close=0x0804d12c write=0x0804a72c read=0x0804af98 __get_errno_ptr=0x0804acc0 delay=0x0804be08 TraceEvent=0x0804b9c4 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
enum { LogConsole = 10000, LogAbort = 20001, SeverityNotice = 4 };
enum { TraceUserEvent = 0x30000020, TraceConsole = 2100, TextSize = 64 };
enum { ErrorPermission = 1, ErrorAgain = 11, ErrorInvalid = 22, ErrorDeadlock = 45, ErrorTimedOut = 260 };
enum { OpenLevelFlags = 0x80, BlockMark = 'K', BufferSize = 12288 };

typedef struct {
    int m_state[2];
} SMutex;

extern int g_tracesWrites __asm__("d_09a5b750");
extern int g_debugLevel __asm__("d_09a5b754");
extern int g_marksBlocks __asm__("d_09a5b75c");
extern volatile int g_isActive __asm__("d_09a5b760");
extern volatile int g_isBuffered __asm__("d_09a5b76c");
extern int g_flushTicks __asm__("d_09a5b770");
extern int g_bufferUsed __asm__("d_09a5b774");
extern int g_bufferFile __asm__("d_09a5b778");
extern SMutex g_consoleLock __asm__("d_09a5b77c");
extern unsigned g_blockNumber __asm__("d_09a5b784");
extern int g_consoleFiles[] __asm__("d_09a5b788");
extern char g_buffer[] __asm__("d_09d13600");
extern const char g_setBuffered[] __asm__("s_098762c4");
extern const char g_traceActive[] __asm__("s_098762e4");
extern const char g_logActive[] __asm__("s_098762f8");
extern const char g_blockEnd[] __asm__("s_09876390");
extern const char g_writeBuffered[] __asm__("s_098763a4");
extern const char g_blockStart[] __asm__("s_098763c0");
extern const char g_changeLevel[] __asm__("s_098763e0");
extern const char g_levelName[] __asm__("s_09876404");
extern const char g_checkActive[] __asm__("s_09876444");
extern const char g_levelSuffix[] __asm__("s_0987645c");
extern const char g_noText[] __asm__("s_09876524");
extern const char g_debugAbort[] __asm__("s_09876528");
extern const char g_debugAbortCode[] __asm__("s_09876544");
extern const char g_lockDeadlock[] __asm__("s_09876564");
extern const char g_lockInvalid[] __asm__("s_09876584");
extern const char g_lockUnknown[] __asm__("s_098765a4");
extern const char g_unlockNotOwner[] __asm__("s_098765d4");
extern const char g_unlockInvalid[] __asm__("s_098765fc");
extern const char g_unlockUnknown[] __asm__("s_0987661c");
extern const char g_putUnbuffered[] __asm__("s_09876650");
extern const char g_putIgnored[] __asm__("s_09876674");
extern const char g_putExit[] __asm__("s_098766a0");

void *memcpy(void *target, const void *source, unsigned size);
void *memset(void *target, int value, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
char *strncat(char *target, const char *source, unsigned size);
int snprintf(char *text, unsigned size, const char *format, ...);
int slogf(int code, int severity, const char *format, ...);
void abort() __attribute__((noreturn));
int open(const char *name, int flags, ...);
int close(int file);
int write(int file, const void *data, int size);
int read(int file, void *data, int size);
int *__get_errno_ptr();
int delay(int milliseconds);
int TraceEvent(int code, ...);
int pthread_mutex_lock(SMutex *mutex);
int pthread_mutex_unlock(SMutex *mutex);
void beginBlocking() __asm__("FUN_08e886d8");
void endBlocking() __asm__("FUN_08e88704");
int getSystemTicks() __asm__("FUN_08e882c4");
const char *getConsoleDirectory() __asm__("FUN_09387ff8");
int getConsoleIndex(int channel) __asm__("FUN_08e89d4c");
void closeConsole(int channel) __asm__("FUN_08e89eb4");
int setPoolUsed(int isUsed) __asm__("FUN_08e8a050");
int setPoolState(unsigned pool, int state) __asm__("FUN_08e8a080");

void setConsoleBuffered(int isBuffered) __asm__("FUN_08e89c88");
void setConsoleActive(int isActive) __asm__("FUN_08e89cd8");
int openConsole(int channel) __asm__("FUN_08e89d70");
int writeConsoleBuffer() __asm__("FUN_08e89f18");
int setDebugLevel(unsigned level) __asm__("FUN_08e8a0f4");
int readDebugLevel(int file) __asm__("FUN_08e8a190");
int checkConsoleActive() __asm__("FUN_08e8a210");
void abortWithText(const char *text) __asm__("FUN_08e8a508");
void abortWithCode(const char *text, int code) __asm__("FUN_08e8a538");
void lockConsole(SMutex *mutex) __asm__("FUN_08e8a56c");
void unlockConsole(SMutex *mutex) __asm__("FUN_08e8a5f4");
int writeConsole(const char *text, int size, int channel) __asm__("FUN_08e8a660");
int flushConsole() __asm__("FUN_08e8ab18");

void setConsoleBuffered(int isBuffered)
{
    char text[TextSize];
    snprintf(text, sizeof(text), g_setBuffered, isBuffered);
    text[sizeof(text) - 1] = 0;
    TraceEvent(TraceUserEvent, TraceConsole, text);
    g_isBuffered = isBuffered;
}

void setConsoleActive(int isActive)
{
    if (isActive != g_isActive) {
        char text[TextSize];
        snprintf(text, sizeof(text), g_traceActive, isActive);
        text[sizeof(text) - 1] = 0;
        TraceEvent(TraceUserEvent, TraceConsole, text);
        g_isActive = isActive;
        slogf(LogConsole, SeverityNotice, g_logActive, g_isActive);
    }
}

int writeConsoleBuffer()
{
    int used = g_bufferUsed;
    if (!used)
        return 1;
    {
        int ticks = getSystemTicks();
        g_flushTicks = ticks;
        if (g_marksBlocks) {
            int length = snprintf(g_buffer + 2 + g_bufferUsed, 200, g_blockEnd, g_blockNumber, used, ticks);
            if (length > 0) {
                g_buffer[g_bufferUsed++] = BlockMark;
                g_buffer[g_bufferUsed++] = length;
                g_bufferUsed += length;
            }
        }
        if (g_tracesWrites) {
            char text[28];
            memcpy(text, g_writeBuffered, 27);
            TraceEvent(TraceUserEvent, TraceConsole, text);
        }
        if (write(g_bufferFile, g_buffer, g_bufferUsed) != g_bufferUsed) {
            close(g_bufferFile);
            g_bufferFile = -1;
            return 0;
        }
        g_bufferUsed = 0;
        if (g_marksBlocks) {
            int length = snprintf(g_buffer + 2, BufferSize - 2, g_blockStart, ++g_blockNumber);
            if (length > 0) {
                g_buffer[g_bufferUsed++] = BlockMark;
                g_buffer[g_bufferUsed++] = length;
                g_bufferUsed += length;
            }
        }
    }
    return 1;
}

int setDebugLevel(unsigned level)
{
    slogf(LogConsole, SeverityNotice, g_changeLevel, level);
    switch (level) {
    case 0:
        setPoolUsed(0);
        break;
    case 1:
        setPoolUsed(1);
        setPoolState(0, 1);
        break;
    case 2:
        setPoolUsed(1);
        setPoolState(0, 0);
        setPoolState(1, 1);
        break;
    case 3:
        setPoolUsed(1);
        setPoolState(0, 0);
        setPoolState(1, 0);
        break;
    default:
        return 0;
    }
    g_debugLevel = level;
    return 1;
}

static inline int changeDebugLevel(int level)
{
    if (g_debugLevel == level)
        return 1;
    return setDebugLevel(level);
}

int readDebugLevel(int file)
{
    char level;
    int size;
    beginBlocking();
    size = read(file, &level, 1);
    endBlocking();
    if (size != 1) {
        if ((size == -1 && *__get_errno_ptr() == ErrorAgain) || size == 0)
            return 1;
        return 0;
    }
    return changeDebugLevel(level);
}

int checkConsoleActive()
{
    char name[TextSize];
    char text[24];
    int isActive = 0;
    int file;
    memcpy(name, g_levelName, 32);
    memset(name + 32, 0, sizeof(name) - 32);
    memcpy(text, g_checkActive, 22);
    TraceEvent(TraceUserEvent, TraceConsole, text);
    if (getConsoleDirectory()) {
        strncpy(name, getConsoleDirectory(), sizeof(name));
        strncat(name, g_levelSuffix, sizeof(name));
    }
    file = open(name, OpenLevelFlags, 0);
    if (file != -1) {
        isActive = 1;
        readDebugLevel(file);
        close(file);
    }
    setConsoleActive(isActive);
    return isActive;
}

void abortWithText(const char *text)
{
    slogf(LogAbort, SeverityNotice, g_debugAbort, text ? text : g_noText);
    abort();
}

void abortWithCode(const char *text, int code)
{
    slogf(LogAbort, SeverityNotice, g_debugAbortCode, text ? text : g_noText, code);
    abort();
}

void lockConsole(SMutex *mutex)
{
    for (;;) {
        int error = pthread_mutex_lock(mutex);
        switch (error) {
        case 0:
            return;
        case ErrorAgain:
        case ErrorTimedOut:
            delay(10);
            break;
        case ErrorDeadlock:
            abortWithText(g_lockDeadlock);
            break;
        case ErrorInvalid:
            abortWithText(g_lockInvalid);
            break;
        default:
            abortWithCode(g_lockUnknown, error);
            break;
        }
    }
}

void unlockConsole(SMutex *mutex)
{
    int error = pthread_mutex_unlock(mutex);
    switch (error) {
    case 0:
        break;
    case ErrorPermission:
        abortWithText(g_unlockNotOwner);
        break;
    case ErrorInvalid:
        abortWithText(g_unlockInvalid);
        break;
    default:
        abortWithCode(g_unlockUnknown, error);
        break;
    }
}

int writeConsole(const char *text, int size, int channel)
{
    int index = getConsoleIndex(channel);
    int file = g_consoleFiles[index];
    if (g_tracesWrites) {
        char message[36];
        memcpy(message, g_putUnbuffered, 33);
        TraceEvent(TraceUserEvent, TraceConsole, message);
    }
    if (file < 0) {
        lockConsole(&g_consoleLock);
        file = g_consoleFiles[index];
        if (file < 0)
            file = openConsole(channel);
        unlockConsole(&g_consoleLock);
        if (file < 0) {
            if (g_tracesWrites) {
                char message[44];
                memcpy(message, g_putIgnored, 43);
                TraceEvent(TraceUserEvent, TraceConsole, message);
            }
            return 0;
        }
    }
    while (size) {
        int written = write(file, text, size);
        if (written < 0) {
            lockConsole(&g_consoleLock);
            closeConsole(channel);
            unlockConsole(&g_consoleLock);
            break;
        }
        if (written == 0) {
            delay(1);
        } else {
            text += written;
            size -= written;
        }
    }
    if (g_tracesWrites) {
        char message[40];
        memcpy(message, g_putExit, 40);
        TraceEvent(TraceUserEvent, TraceConsole, message);
    }
    return 0;
}

int flushConsole()
{
    if (g_isBuffered) {
        lockConsole(&g_consoleLock);
        writeConsoleBuffer();
        unlockConsole(&g_consoleLock);
    }
    return 0;
}
