#ifndef CGNTRACE_H
#define CGNTRACE_H

#pragma interface

struct CGnTraceContext {
    const char *m_file;
    int m_line;
    const char *m_name;
};

struct CGnThreadInfo {
    int m_processId;
    int m_threadId;
    int m_clock;
    int m_c;
    int m_10;
};

struct CGnTraceAssert;
struct CGnTraceMessage;

class CGnTraceAdministration {
public:
    CGnTraceAdministration();
    virtual ~CGnTraceAdministration();
    virtual void trace(double time, const CGnTraceMessage &message, const CGnThreadInfo *thread, const char *format,
                       __builtin_va_list arguments) = 0;
    virtual void traceAssert(double time, const CGnTraceAssert &assertion, const CGnThreadInfo *thread,
                             const char *format, __builtin_va_list arguments) = 0;
    virtual void traceContext(double time, const CGnTraceContext &context, const CGnThreadInfo *thread,
                              unsigned depth) = 0;
    virtual bool isEnabled(int level) = 0;
};

void openTrace() __asm__("FUN_080b57bc");
void closeTrace() __asm__("FUN_080b580c");

extern CGnTraceAdministration *gnTrace __asm__("d_09a318d4");

inline int isTraceEnabled(int level)
{
    if (gnTrace)
        return gnTrace->isEnabled(level);
    return 0;
}

enum CGnTraceLevel { GnFatal = 1, GnError = 2, GnWarning = 4, GnStatus = 16, GnInfo = 32 };

class CGnTraceScope {
public:
    CGnTraceScope(const CGnTraceContext *context) : m_context(context), m_check(~(unsigned)this) {}
    ~CGnTraceScope() { m_check = 0; }

    const CGnTraceContext *const m_context;
    unsigned m_check;
};

class CGnTraceNull {
public:
    CGnTraceNull() {}
    ~CGnTraceNull() {}
};

struct CGnTraceMessage {
    CGnTraceMessage(const CGnTraceContext *context) : m_context(context) {}
    ~CGnTraceMessage() {}
    void print(const char *format, ...) const __asm__("FUN_080b5b28");

    const CGnTraceContext *const m_context;
};

struct CGnTraceAssert {
    CGnTraceAssert(const CGnTraceContext *context, int level, int line, const char *condition)
        : m_context(context), m_level(level), m_line(line), m_condition(condition)
    {
    }
    ~CGnTraceAssert() {}
    void print(const char *format, ...) const __asm__("FUN_080b5b98");

    const CGnTraceContext *const m_context;
    const int m_level;
    const int m_line;
    const char *const m_condition;
};

#define GN_DEBUG() CGnTraceNull()

#define GN_DISABLED_TRACE(context) \
    do { \
        if (false) \
            static_cast<void>(CGnTraceMessage(context)); \
    } while (0)

#define GN_TRACE(context, level, arguments) \
    do { \
        if (isTraceEnabled(level)) \
            CGnTraceMessage(context).print arguments; \
    } while (0)

#define GN_ASSERT(context, level, line, condition, arguments) \
    do { \
        if (isTraceEnabled(level)) \
            CGnTraceAssert(context, level, line, condition).print arguments; \
    } while (0)

#define GN_LIGHT_ASSERT(expression, context, level, line, condition, arguments) \
    do { \
        if (!(expression) && isTraceEnabled(level)) \
            (CGnTraceScope(context), CGnTraceAssert(context, level, line, condition).print arguments); \
    } while (0)

#endif
