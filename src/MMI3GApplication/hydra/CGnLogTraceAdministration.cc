/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN22CGnTraceAdministrationC2Ev=0x080b5860 _ZN25CGnLogTraceAdministrationC1Ev=0x080b6064 _ZTV25CGnLogTraceAdministration=0x093de5a0 _ZN6CMutexC1EPKc=0x080b63fc memcpy=0x08049910 */
#include "CGnLogTraceAdministration.h"
#include "CGnSystem.h"

enum { MaximumTextLength = 255 };

extern const char traceIndentation[16][16] __asm__("d_093de5c0");
extern const char s_contextFormat[] __asm__("s_093de6c8");
extern const char s_messageFormat[] __asm__("s_093de710");
extern const char s_assertFormat[] __asm__("s_093de6e8");
extern const char s_assertContextFormat[] __asm__("s_093de700");
extern const char s_logTraceAdministration[] __asm__("s_093de74c");
extern const char s_created[] __asm__("s_093de768");

void flushLog() __asm__("FUN_08181360");
unsigned getLogBufferSize() __asm__("FUN_08181730");
void *getLogBuffer() __asm__("FUN_0818138c");
int sendLogBuffer(int kind, unsigned char length, void *buffer) __asm__("FUN_081815ac");
extern "C" void *memcpy(void *destination, const void *source, unsigned size);
const char *getBaseName(const char *path) __asm__("FUN_080b63b0");
unsigned clamp(unsigned value, unsigned minimum, unsigned maximum) __asm__("FUN_080b5c08");

unsigned clamp(unsigned value, unsigned minimum, unsigned maximum)
{
    if (value < minimum)
        return minimum;
    if (value > maximum)
        return maximum;
    return value;
}

inline unsigned getMinimum(unsigned a, unsigned b)
{
    if (a < b)
        return a;
    return b;
}

void CGnLogTraceAdministration::traceContext(double time, const CGnTraceContext &context, const CGnThreadInfo *thread,
                                             unsigned depth)
{
    char text[256];
    CGnTimeText timeText;
    unsigned length = formatText(text, MaximumTextLength, s_contextFormat, formatTime(time, timeText), thread->m_processId,
                                 thread->m_threadId, traceIndentation[clamp(depth, 0, 15)], context.m_name,
                                 getBaseName(context.m_file), context.m_line);
    if (length > MaximumTextLength)
        length = MaximumTextLength;
    text[length] = '\n';
    write(text, length + 1);
    flushLog();
}

void CGnLogTraceAdministration::write(const char *text, unsigned length)
{
    m_mutex.lock();
    while (length) {
        void *buffer = getLogBuffer();
        if (!buffer)
            break;
        unsigned size = length;
        if (length >= m_bufferSize)
            size = m_bufferSize;
        memcpy(buffer, text, size);
        length -= size;
        text += size;
        sendLogBuffer(72, size, buffer);
    }
    m_mutex.unlock();
}

CGnLogTraceAdministration::CGnLogTraceAdministration() : m_mutex(s_logTraceAdministration)
{
    unsigned size = getLogBufferSize();
    m_bufferSize = getMinimum(size, MaximumTextLength);
    char text[256];
    unsigned length = formatText(text, MaximumTextLength, s_created, m_bufferSize);
    if (length > MaximumTextLength)
        length = MaximumTextLength;
    text[length] = '\n';
    write(text, length + 1);
}

void CGnLogTraceAdministration::trace(double time, const CGnTraceMessage &, const CGnThreadInfo *thread,
                                      const char *format, __builtin_va_list arguments)
{
    char text[256];
    CGnTimeText timeText;
    int available = MaximumTextLength;
    int length = formatText(text, available, s_messageFormat, formatTime(time, timeText), thread->m_processId,
                            thread->m_threadId);
    bool isComplete = (length >= 0) & (length <= available);
    if (isComplete) {
        available -= length;
        int added = formatText(text + length, available, format, arguments);
        isComplete = (added >= 0) & (added <= available);
        if (isComplete)
            length += added;
    }
    if (!isComplete)
        length = MaximumTextLength;
    text[length] = '\n';
    write(text, length + 1);
}

inline const char *getCondition(const CGnTraceAssert &assertion)
{
    return assertion.m_condition;
}

inline int getLine(const CGnTraceAssert &assertion)
{
    return assertion.m_line;
}

inline int hasLevel(unsigned level, int bit)
{
    return (level >> bit) & 1;
}

void CGnLogTraceAdministration::traceAssert(double time, const CGnTraceAssert &assertion, const CGnThreadInfo *thread,
                                            const char *format, __builtin_va_list arguments)
{
    char text[256];
    text[0] = 'I';
    text[1] = 'S';
    text[2] = 'D';
    text[3] = 'B';
    text[4] = '$';
    if (hasLevel(assertion.m_level, 0))
        text[5] = 'F';
    else if (hasLevel(assertion.m_level, 1))
        text[5] = 'E';
    else if (hasLevel(assertion.m_level, 2))
        text[5] = 'W';
    else
        text[5] = 'A';
    text[6] = '+';
    CGnTimeText timeText;
    int available = MaximumTextLength - 7;
    int length = formatText(text + 7, available, s_assertFormat, formatTime(time, timeText), thread->m_processId,
                            thread->m_threadId, getCondition(assertion));
    bool isComplete = (length >= 0) & (length <= available);
    if (isComplete) {
        length += 7;
        available = MaximumTextLength - length;
        int added = formatText(text + length, available, format, arguments);
        isComplete = (added >= 0) & (added <= available);
        if (isComplete) {
            length += added;
            available = MaximumTextLength - length;
            added = formatText(text + length, available, s_assertContextFormat, assertion.m_context->m_name,
                               assertion.m_context->m_file, getLine(assertion));
            isComplete = (added >= 0) & (added <= available);
            if (isComplete)
                length += added;
        }
    }
    if (!isComplete)
        length = MaximumTextLength;
    text[length] = '\n';
    write(text, length + 1);
    flushLog();
}
