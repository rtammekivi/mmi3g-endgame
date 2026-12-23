/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc strncpy=0x0804b1ac strncat=0x0804b52c slogf=0x0804b660 open=0x0804cc5c close=0x0804d12c read=0x0804af98 TraceEvent=0x0804b9c4 */
enum { LogConsole = 10000, SeverityNotice = 4, TraceUserEvent = 0x30000020, TraceConsole = 2100 };
enum { TextSize = 64, OpenReadFlags = 0x80, OpenWriteFlags = 0x81 };
enum { BufferSize = 12288, MinRoom = 9, HeaderSize = 2, MaxChunk = 255, FlushTicks = 75 };

typedef struct {
    int m_state[2];
} SMutex;

extern int g_tracesWrites __asm__("d_09a5b750");
extern volatile int g_isActive __asm__("d_09a5b760");
extern volatile int g_isBuffered __asm__("d_09a5b76c");
extern int g_flushTicks __asm__("d_09a5b770");
extern volatile int g_bufferUsed __asm__("d_09a5b774");
extern int g_bufferFile __asm__("d_09a5b778");
extern SMutex g_consoleLock __asm__("d_09a5b77c");
extern char g_buffer[] __asm__("d_09d13600");
extern const char g_putBuffered[] __asm__("s_098766c8");
extern const char g_bufferName[] __asm__("s_098766e8");
extern const char g_statusName[] __asm__("s_09876728");
extern const char g_statusSuffix[] __asm__("s_09876768");
extern const char g_bufferSuffix[] __asm__("s_09876774");
extern const char g_noText[] __asm__("s_09876780");
extern const char g_notAvailable[] __asm__("s_098767c0");
extern const char g_openFailed[] __asm__("s_098767d0");
extern const char g_putFallback[] __asm__("s_0987681c");
extern const char g_putExit[] __asm__("s_0987684c");
extern const char g_putInactive[] __asm__("s_09876874");

void *memcpy(void *target, const void *source, unsigned size);
void *memset(void *target, int value, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
char *strncat(char *target, const char *source, unsigned size);
int slogf(int code, int severity, const char *format, ...);
int open(const char *name, int flags, ...);
int close(int file);
int read(int file, void *data, int size);
int TraceEvent(int code, ...);
int getSystemTicks() __asm__("FUN_08e882c4");
void enterBlockingCall() __asm__("FUN_08e886d8");
void leaveBlockingCall() __asm__("FUN_08e88704");
const char *getConsoleDirectory() __asm__("FUN_09387ff8");
int writeConsoleBuffer() __asm__("FUN_08e89f18");
void lockConsole(SMutex *mutex) __asm__("FUN_08e8a56c");
void unlockConsole(SMutex *mutex) __asm__("FUN_08e8a5f4");
int writeConsole(const char *text, int size, int channel) __asm__("FUN_08e8a660");
int putConsole(const char *text, int size, int channel) __asm__("FUN_08e8a7a8");

static inline int putBuffered(const char *text, int size, int channel)
{
    const char *position = text;
    unsigned rest = size;
    if (g_tracesWrites) {
        char message[32];
        memcpy(message, g_putBuffered, 31);
        TraceEvent(TraceUserEvent, TraceConsole, message);
    }
    lockConsole(&g_consoleLock);
    if (g_bufferFile == -1) {
        char name[TextSize];
        char statusName[TextSize];
        int file;
        memcpy(name, g_bufferName, 31);
        memset(name + 31, 0, sizeof(name) - 31);
        memcpy(statusName, g_statusName, 33);
        memset(statusName + 33, 0, sizeof(statusName) - 33);
        if (getConsoleDirectory()) {
            strncpy(statusName, getConsoleDirectory(), sizeof(statusName));
            strncat(statusName, g_statusSuffix, sizeof(statusName));
        }
        TraceEvent(TraceUserEvent, TraceConsole, statusName);
        file = open(statusName, OpenReadFlags, 0);
        if (file >= 0) {
            char status[2];
            int count;
            enterBlockingCall();
            count = read(file, status, sizeof(status));
            leaveBlockingCall();
            if (count == sizeof(status) && status[0] && g_bufferFile < 0) {
                if (getConsoleDirectory()) {
                    strncpy(name, getConsoleDirectory(), sizeof(name));
                    strncat(name, g_bufferSuffix, sizeof(name));
                }
                g_bufferFile = open(name, OpenWriteFlags, 0);
            }
            close(file);
        } else {
            char message[TextSize];
            message[0] = g_noText[0];
            memset(message + 1, 0, sizeof(message) - 1);
            strncpy(message, name, sizeof(message));
            strncat(message, g_notAvailable, sizeof(message));
            TraceEvent(TraceUserEvent, TraceConsole, message);
        }
    }
    if (g_bufferFile < 0) {
        slogf(LogConsole, SeverityNotice, g_openFailed);
        g_isBuffered = 0;
        unlockConsole(&g_consoleLock);
        if (g_tracesWrites) {
            char message[48];
            memcpy(message, g_putFallback, 46);
            TraceEvent(TraceUserEvent, TraceConsole, message);
        }
        return writeConsole(text, size, channel);
    }
    for (;;) {
        unsigned room = BufferSize - g_bufferUsed;
        if (room <= MinRoom) {
            if (!writeConsoleBuffer())
                break;
        } else if (rest) {
            unsigned chunk = rest;
            int used;
            if (rest + HeaderSize >= room)
                chunk = room - HeaderSize;
            if (chunk > MaxChunk)
                chunk = MaxChunk;
            used = g_bufferUsed;
            g_buffer[used++] = channel;
            g_buffer[used++] = chunk;
            g_bufferUsed = used;
            memcpy(g_buffer + used, position, chunk);
            g_bufferUsed += chunk;
            position += chunk;
            rest -= chunk;
        } else {
            if ((unsigned)(getSystemTicks() - g_flushTicks) > FlushTicks)
                writeConsoleBuffer();
            break;
        }
    }
    unlockConsole(&g_consoleLock);
    if (g_tracesWrites) {
        char message[40];
        memcpy(message, g_putExit, 38);
        TraceEvent(TraceUserEvent, TraceConsole, message);
    }
    return 0;
}

int putConsole(const char *text, int size, int channel)
{
    int result = 0;
    if (g_isActive) {
        if (g_isBuffered)
            result = (short)putBuffered(text, size, channel);
        else
            result = writeConsole(text, size, channel);
    } else {
        char message[32];
        memcpy(message, g_putInactive, 30);
        TraceEvent(TraceUserEvent, TraceConsole, message);
    }
    return result;
}
