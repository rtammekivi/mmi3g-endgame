/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN22CGnTraceAdministrationC2Ev=0x080b5860 _ZN25CGnLogTraceAdministrationC1Ev=0x080b6064 _ZTV25CGnLogTraceAdministration=0x093de5a0 _ZN6CMutexC1EPKc=0x080b63fc */
#include "CGnLogTraceAdministration.h"
#include "CGnSystem.h"

enum { MaximumTextLength = 255 };

extern const char traceIndentation[16][16] __asm__("d_093de5c0");
extern const char s_contextFormat[] __asm__("s_093de6c8");
extern const char s_logTraceAdministration[] __asm__("s_093de74c");
extern const char s_created[] __asm__("s_093de768");

void flushLog() __asm__("FUN_08181360");
unsigned getLogBufferSize() __asm__("FUN_08181730");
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
