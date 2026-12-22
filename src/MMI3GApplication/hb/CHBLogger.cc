/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBStringC1ERKS_=0x08078b38 memcpy=0x08049910 sprintf=0x0804bf58 _ZZN9CHBLogger5writeEjNS_5EKindEPKc17__builtin_va_listE10bufferSize=0x09d102ec _ZGVZN9CHBLogger5writeEjNS_5EKindEPKc17__builtin_va_listE10bufferSize=0x09d102e4 */
#include "CHBLogger.h"

extern "C" int sprintf(char *to, const char *fmt, ...);
extern "C" void *memcpy(void *to, const void *from, unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbFormatV(char *buf, unsigned size, const char *fmt, __builtin_va_list ap) __asm__("FUN_08080870");
unsigned processMilliseconds() __asm__("FUN_08df1770");
int mcEnabled(char module, unsigned level) __asm__("FUN_08180eb0");
int mcSetDefault(unsigned level) __asm__("FUN_08180f50");
char *mcGetBuffer() __asm__("FUN_0818138c");
int mcBufferSize() __asm__("FUN_08181730");
int mcLogBuffer(char module, unsigned char length, char *buffer) __asm__("FUN_081815ac");

extern const char s_file[] __asm__("s_0985a6cc");
extern const char s_noKind[] __asm__("s_0985a6dc");
extern const char s_warning[] __asm__("s_0985a6e0");
extern const char s_error[] __asm__("s_0985a6e4");
extern const char s_fatal[] __asm__("s_0985a6e8");
extern const char s_assert[] __asm__("s_0985a6ec");
extern const char s_header[] __asm__("s_0985a6f0");

CHBLogger::CHBLogger(const CHBString &name, int console) : m_name(name), m_console(console), m_time(0)
{
    if (m_name.length() == 0)
        hbAssertFailed(50, s_file);
    int isInvalid = (m_console < '0' || m_console > '9') && (m_console < 'A' || m_console > 'Z') &&
                    (m_console < 'a' || m_console > 'z');
    if (isInvalid)
        hbAssertFailed(53, s_file);
}

void CHBLogger::write(unsigned level, EKind kind, const char *fmt, __builtin_va_list ap)
{
    if (level > 3)
        hbAssertFailed(218, s_file);
    static int bufferSize = mcBufferSize();
    char *buffer = mcGetBuffer();
    if (buffer) {
        const char *kindName = 0;
        switch (kind) {
        case KIND_INFO:
            kindName = s_noKind;
            break;
        case KIND_WARNING:
            kindName = s_warning;
            break;
        case KIND_ERROR:
            kindName = s_error;
            break;
        case KIND_FATAL:
            kindName = s_fatal;
            break;
        case KIND_ASSERT:
            kindName = s_assert;
            break;
        }
        int headerLength = sprintf(buffer, s_header, m_name.c_str(), kindName, m_time);
        int length = hbFormatV(buffer + headerLength, bufferSize - headerLength, fmt, ap);
        if (length >= 0 && length + headerLength < bufferSize - 1) {
            if (buffer[length + headerLength] != '\n') {
                buffer[length + headerLength] = '\n';
                length++;
                if (length + headerLength > bufferSize)
                    hbAssertFailed(260, s_file);
            }
            mcLogBuffer(m_console, length + headerLength, buffer);
        } else {
            char text[2048];
            length = hbFormatV(text, sizeof(text), fmt, ap);
            if ((unsigned)length >= sizeof(text) - 1)
                hbAssertFailed(274, s_file);
            mcLogBuffer(m_console, headerLength, buffer);
            if (text[length] != '\n') {
                text[length] = '\n';
                length++;
                if (length > (int)sizeof(text))
                    hbAssertFailed(288, s_file);
            }
            int size = bufferSize;
            for (int done = 0; done < length;) {
                if (length - done < bufferSize)
                    size = length - done;
                buffer = mcGetBuffer();
                if (!buffer) {
                    hbAssertFailed(303, s_file);
                    return;
                }
                memcpy(buffer, text + done, size);
                mcLogBuffer(m_console, size, buffer);
                done += size;
            }
        }
    } else if (mcSetDefault(0)) {
        hbAssertFailed(318, s_file);
    }
}

void CHBLogger::fatal(int level, const char *fmt, ...)
{
    unsigned char number = level;
    if (!mcEnabled(m_console, number))
        return;
    m_time = processMilliseconds();
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    write(number, KIND_FATAL, fmt, ap);
}

void CHBLogger::error(int level, const char *fmt, ...)
{
    unsigned char number = level;
    if (!mcEnabled(m_console, number))
        return;
    m_time = processMilliseconds();
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    write(number, KIND_ERROR, fmt, ap);
}

void CHBLogger::error(unsigned level, const char *fmt, ...)
{
    if (!mcEnabled(m_console, level))
        return;
    m_time = processMilliseconds();
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    write(level, KIND_ERROR, fmt, ap);
}

void CHBLogger::warning(int level, const char *fmt, ...)
{
    unsigned char number = level;
    if (!mcEnabled(m_console, number))
        return;
    m_time = processMilliseconds();
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    write(number, KIND_WARNING, fmt, ap);
}

void CHBLogger::warning(unsigned level, const char *fmt, ...)
{
    if (!mcEnabled(m_console, level))
        return;
    m_time = processMilliseconds();
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    write(level, KIND_WARNING, fmt, ap);
}

void CHBLogger::info(int level, const char *fmt, ...)
{
    unsigned char number = level;
    if (!mcEnabled(m_console, number))
        return;
    m_time = processMilliseconds();
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    write(number, KIND_INFO, fmt, ap);
}

void CHBLogger::info(unsigned level, const char *fmt, ...)
{
    if (!mcEnabled(m_console, level))
        return;
    m_time = processMilliseconds();
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    write(level, KIND_INFO, fmt, ap);
}
