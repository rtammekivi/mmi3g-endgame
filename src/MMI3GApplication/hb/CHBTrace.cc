/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CHBTraceInfoC1EPKc=0x080795a8 _ZN12CHBTraceTextC1EiPKc17__builtin_va_list=0x080799dc _ZN12CHBTraceTextD1Ev=0x08079674 memcpy=0x08049910 _ZN20CHBTraceInfoRegistryC1Ev=0x080951b4 _Znwj=0x0807e738 */
typedef __builtin_va_list va_list;
#include "CHBTrace.h"

enum { TRACE_ERROR = 2, TRACE_SCOPE_ENTER = 4, TRACE_SCOPE_LEAVE = 8, TRACE_WARNING = 32, TRACE_INFO = 64 };

class CHBTracer {
public:
    int isSuspended() __asm__("FUN_0807ad42");
    void write(int level, const char *text, const CHBTraceInfo *info) __asm__("FUN_0807a238");
};

class CHBTraceInfoList {
public:
    void append(const CHBTraceInfo *const &info) __asm__("FUN_0805f580");

    int m_count;
    int m_capacity;
    const CHBTraceInfo **m_data;
    const CHBTraceInfo *m_default;
};

class CHBTraceInfoRegistry {
public:
    CHBTraceInfoRegistry();
    unsigned short registerInfo(CHBTraceInfo *info) __asm__("FUN_08095908");

private:
    CHBTraceInfoList m_infos;
    int m_16;
    int m_20;
};

void *operator new(unsigned size) throw();

CHBTracer *hbTracer() __asm__("FUN_0807a430");
CHBTracer *hbTracerIfRunning() __asm__("FUN_0807a444");
int hbVsnprintf(char *buf, unsigned size, const char *fmt, va_list ap) __asm__("FUN_08084ba0");
CHBTraceInfoRegistry *hbTraceRegistry() __asm__("FUN_080951dc");
extern CHBTraceInfoRegistry *s_traceRegistry __asm__("d_09a318a0");
extern CHBTraceInfo s_nullTraceInfo __asm__("d_09a6b8d4");

struct CHBTraceInfo {
    CHBTraceInfo(const char *name);

    int levelEnabled(int level) const { return (level & m_levels) != 0; }

    const char *m_name;
    char m_levels;
    char m_5;
    char m_6;
    short m_id;
};

class CHBTraceText {
public:
    CHBTraceText(int flags, const char *fmt, va_list ap);
    ~CHBTraceText();
    const char *c_str() const __asm__("FUN_08079682");

private:
    char m_buf[400];
};

CHBTraceInfo::CHBTraceInfo(const char *name) : m_name(name), m_levels(0), m_5(1), m_6(0), m_id(0)
{
    m_id = hbTraceRegistry()->registerInfo(this);
}

CHBTrace::~CHBTrace()
{
    if (isEnabled(TRACE_SCOPE_ENTER)) {
        const char *name = m_info->m_name;
        hbTracer()->write(TRACE_SCOPE_LEAVE, name, m_info);
    }
}

CHBTrace::CHBTrace(const CHBTraceInfo *info) : m_info(info)
{
    if (isEnabled(TRACE_SCOPE_ENTER)) {
        const char *name = m_info->m_name;
        hbTracer()->write(TRACE_SCOPE_ENTER, name, m_info);
    }
}

void CHBTrace::debug(const char *fmt, ...)
{
    va_list ap;
    __builtin_va_start(ap, fmt);
    CHBTracer *tracer = hbTracer();
    CHBTraceText text(0, fmt, ap);
    tracer->write(TRACE_INFO, text.c_str(), m_info);
}

void CHBTrace::error(const char *fmt, ...)
{
    if (isEnabled(TRACE_ERROR)) {
        va_list ap;
        __builtin_va_start(ap, fmt);
        CHBTracer *tracer = hbTracer();
        CHBTraceText text(0, fmt, ap);
        tracer->write(TRACE_ERROR, text.c_str(), m_info);
    }
}

void CHBTrace::warning(const char *fmt, ...)
{
    if (isEnabled(TRACE_WARNING)) {
        va_list ap;
        __builtin_va_start(ap, fmt);
        CHBTracer *tracer = hbTracer();
        CHBTraceText text(0, fmt, ap);
        tracer->write(TRACE_WARNING, text.c_str(), m_info);
    }
}

void CHBTrace::info(const char *fmt, ...)
{
    if (isEnabled(TRACE_INFO)) {
        va_list ap;
        __builtin_va_start(ap, fmt);
        CHBTracer *tracer = hbTracer();
        CHBTraceText text(0, fmt, ap);
        tracer->write(TRACE_INFO, text.c_str(), m_info);
    }
}

void CHBTrace::critical(const char *fmt, ...)
{
    va_list ap;
    __builtin_va_start(ap, fmt);
    CHBTracer *tracer = hbTracer();
    CHBTraceText text(0, fmt, ap);
    tracer->write(TRACE_ERROR, text.c_str(), m_info);
}

void CHBTrace::alert(const char *fmt, ...)
{
    va_list ap;
    __builtin_va_start(ap, fmt);
    CHBTracer *tracer = hbTracer();
    CHBTraceText text(0, fmt, ap);
    tracer->write(TRACE_WARNING, text.c_str(), m_info);
}

CHBTraceInfoRegistry *hbTraceRegistry()
{
    if (s_traceRegistry == 0)
        s_traceRegistry = new CHBTraceInfoRegistry;
    return s_traceRegistry;
}

unsigned short CHBTraceInfoRegistry::registerInfo(CHBTraceInfo *info)
{
    unsigned short id = 0;
    if (info != &s_nullTraceInfo) {
        m_infos.append(info);
        id = m_infos.m_count - 1;
    }
    return id;
}

bool CHBTrace::isEnabled(int level)
{
    bool enabled = false;
    CHBTracer *tracer = hbTracerIfRunning();
    if (tracer && !tracer->isSuspended()) {
        if (m_info->levelEnabled(level)) {
            if (m_info->m_5)
                enabled = true;
        }
    }
    return enabled;
}

CHBTraceText::CHBTraceText(int flags, const char *fmt, va_list ap)
{
    int ok = 0;
    if (fmt)
        ok = hbVsnprintf(m_buf, sizeof(m_buf), fmt, ap) != -1;
    if (!ok)
        m_buf[0] = 0;
}
