#ifndef CGNTRACE_H
#define CGNTRACE_H

#pragma interface

struct CGnTraceContext;

class CGnTraceAdministration {
public:
    CGnTraceAdministration();
    virtual ~CGnTraceAdministration();
    virtual void trace() = 0;
    virtual void traceAssert() = 0;
    virtual void traceText() = 0;
    virtual bool isEnabled(int level) = 0;
};

extern CGnTraceAdministration *gnTrace __asm__("d_09a318d4");

inline int isTraceEnabled(int level)
{
    return gnTrace && gnTrace->isEnabled(level);
}

enum CGnTraceLevel { GnFatal = 1, GnError = 2, GnWarning = 4, GnStatus = 16, GnInfo = 32 };

class CGnTraceScope {
public:
    CGnTraceScope(const CGnTraceContext *context) : m_context(context), m_check(~(unsigned)this) {}
    ~CGnTraceScope() { m_check = 0; }

    const CGnTraceContext *m_context;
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

#endif
