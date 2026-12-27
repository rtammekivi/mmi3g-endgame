/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -fno-regmove */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc strncpy=0x0804b1ac strncat=0x0804b52c snprintf=0x080492f0 strlen=0x0804cc08 strcat=0x0804a8ec open=0x0804cc5c read=0x0804af98 __get_errno_ptr=0x0804acc0 TraceEvent=0x0804b9c4 */
enum { TraceUserEvent = 0x30000020, TraceConsole = 2100, TextSize = 64 };
enum { OpenConsoleFlags = 0x82, ErrorAgain = 11 };

typedef struct {
    int m_state[2];
} SMutex;

extern volatile int g_isActive __asm__("d_09a5b760");
extern SMutex g_consoleLock __asm__("d_09a5b77c");
extern int g_consoleFiles[] __asm__("d_09a5b788");
extern const char g_consoleName[] __asm__("s_09876310");
extern const char g_consoleSuffix[] __asm__("s_09876350");
extern const char g_openConsole[] __asm__("s_09876358");
extern const char g_openFailed[] __asm__("s_09876368");
extern const char g_nullFill[] __asm__("s_09876384");
extern const char g_readConsole[] __asm__("s_09876894");
extern short g_pendingInput[] __asm__("d_09d166c8");

void *memcpy(void *target, const void *source, unsigned size);
void *memset(void *target, int value, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
char *strncat(char *target, const char *source, unsigned size);
unsigned strlen(const char *text);
char *strcat(char *target, const char *source);
int snprintf(char *text, unsigned size, const char *format, ...);
int open(const char *name, int flags, ...);
int read(int file, void *data, int size);
int *__get_errno_ptr();
int TraceEvent(int code, ...);
const char *getConsoleDirectory() __asm__("FUN_09387ff8");
int getConsoleIndex(int channel) __asm__("FUN_08e89d4c");
void closeConsole(int channel) __asm__("FUN_08e89eb4");
void lockConsole(SMutex *mutex) __asm__("FUN_08e8a56c");
void unlockConsole(SMutex *mutex) __asm__("FUN_08e8a5f4");
void beginBlocking() __asm__("FUN_08e886d8");
void endBlocking() __asm__("FUN_08e88704");

int openConsole(int channel) __asm__("FUN_08e89d70");
int hasConsoleInput(int channel) __asm__("FUN_08e8ab5c");

int openConsole(int channel)
{
    char name[TextSize];
    char text[14];
    char message[TextSize];
    int index;
    int file;
    char letter;
    memcpy(name, g_consoleName, 27);
    memset(name + 27, 0, sizeof(name) - 27);
    index = getConsoleIndex(channel);
    file = g_consoleFiles[index];
    letter = '0' + index;
    if (file == -1) {
        if (getConsoleDirectory()) {
            strncpy(name, getConsoleDirectory(), sizeof(name));
            strncat(name, g_consoleSuffix, sizeof(name));
        }
        name[strlen(name) - 1] = letter;
        memcpy(text, g_openConsole, sizeof(text));
        text[12] = letter;
        TraceEvent(TraceUserEvent, TraceConsole, text);
        file = open(name, OpenConsoleFlags, 0);
        if (file == -1) {
            snprintf(message, sizeof(message), g_openFailed, letter);
            message[sizeof(message) - 1] = 0;
            if (strlen(message) <= 7)
                strcat(message, g_nullFill);
            TraceEvent(TraceUserEvent, TraceConsole, message);
        }
        g_consoleFiles[index] = file;
    }
    return file;
}

int hasConsoleInput(int channel)
{
    char key;
    char message[TextSize];
    int file;
    int size;
    int index = getConsoleIndex(channel);
    snprintf(message, sizeof(message), g_readConsole, channel);
    message[sizeof(message) - 1] = 0;
    if (strlen(message) <= 7)
        strcat(message, g_nullFill);
    TraceEvent(TraceUserEvent, TraceConsole, message);
    if (g_pendingInput[index])
        return 1;
    file = g_consoleFiles[index];
    if (file < 0 && g_isActive) {
        lockConsole(&g_consoleLock);
        file = openConsole(channel);
        unlockConsole(&g_consoleLock);
    }
    if (file < 0)
        return 0;
    beginBlocking();
    size = read(file, &key, 1);
    endBlocking();
    switch (size) {
    case 1:
        g_pendingInput[index] = key;
        return 1;
    case 0:
        return 0;
    case -1:
        if (*__get_errno_ptr() == ErrorAgain)
            return 0;
    }
    lockConsole(&g_consoleLock);
    closeConsole(channel);
    unlockConsole(&g_consoleLock);
    return 0;
}
