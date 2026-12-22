/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/browser -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

struct FILE;

FILE *fopen(const char *name, const char *mode) __asm__("FUN_0804b778");
int fclose(FILE *file) __asm__("FUN_0804b98c");
unsigned fwrite(const void *data, unsigned size, unsigned n, FILE *file) __asm__("FUN_0804c5e8");
int sprintf(char *text, const char *format, ...) __asm__("FUN_0804bf58");
void *memset(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
unsigned hbMilliseconds() __asm__("FUN_080807ac");

extern const char sourceFile[] __asm__("s_099313cc");
extern const char appendMode[] __asm__("s_099313c4");
extern const char timeSuffixFormat[] __asm__("s_099313e4");
extern const char logDirectory[] __asm__("s_099313f4");
extern const char logExtension[] __asm__("s_099313fc");
extern const char timeStampFormat[] __asm__("s_09931404");

class CHBBrFileLogging {
public:
    bool open() __asm__("FUN_08f6ef80");
    void close() __asm__("FUN_08f6efb8");
    void splitTime(int *hours, int *minutes, int *seconds, int *milliseconds) __asm__("FUN_08f6efe8");
    void setName(const CHBString &name) __asm__("FUN_08f6f12c");
    void create(const CHBString &name) __asm__("FUN_08f6f1e8");
    void write(const char *text, int size, bool withTime) __asm__("FUN_08f6f258");

private:
    FILE *m_file;
    CHBString m_name;
    int m_closed;
};

bool CHBBrFileLogging::open()
{
    bool opened = false;
    m_file = fopen(m_name.c_str(), appendMode);
    if (m_file) {
        m_closed = 0;
        opened = true;
    }
    return opened;
}

void CHBBrFileLogging::splitTime(int *hours, int *minutes, int *seconds, int *milliseconds)
{
    if (!hours) {
        hbAssertFailed(110, sourceFile);
        return;
    }
    if (!minutes) {
        hbAssertFailed(110, sourceFile);
        return;
    }
    if (!seconds) {
        hbAssertFailed(110, sourceFile);
        return;
    }
    if (!milliseconds) {
        hbAssertFailed(110, sourceFile);
        return;
    }
    unsigned time = hbMilliseconds();
    time %= 86400000;
    *hours = time / 3600000;
    time %= 3600000;
    *minutes = time / 60000;
    time %= 60000;
    *seconds = time / 1000;
    time %= 1000;
    *milliseconds = time;
}

void CHBBrFileLogging::setName(const CHBString &name)
{
    char suffix[80];
    CHBString path;
    int hours, minutes, seconds, milliseconds;
    splitTime(&hours, &minutes, &seconds, &milliseconds);
    sprintf(suffix, timeSuffixFormat, hours, minutes, seconds, milliseconds);
    path = logDirectory;
    path.append(name);
    path.append(suffix);
    path.append(logExtension);
    m_name = path;
}

void CHBBrFileLogging::create(const CHBString &name)
{
    setName(name);
    m_file = fopen(m_name.c_str(), appendMode);
    if (m_file) {
        fclose(m_file);
        m_file = 0;
        m_closed = 1;
    }
}

void CHBBrFileLogging::write(const char *text, int size, bool withTime)
{
    if (open()) {
        fwrite(text, 1, size - 1, m_file);
        if (withTime) {
            char stamp[20];
            memset(stamp, 0, sizeof(stamp));
            int hours, minutes, seconds, milliseconds;
            splitTime(&hours, &minutes, &seconds, &milliseconds);
            int length = sprintf(stamp, timeStampFormat, hours, minutes, seconds, milliseconds);
            if (length > 0)
                fwrite(stamp, 1, length, m_file);
        }
        close();
    }
}
