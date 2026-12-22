#ifndef CGNLOGTRACEADMINISTRATION_H
#define CGNLOGTRACEADMINISTRATION_H

#pragma interface

#include "CGnTrace.h"
#include "CMutex.h"

class CGnLogTraceAdministration : public CGnTraceAdministration {
public:
    CGnLogTraceAdministration();
    virtual ~CGnLogTraceAdministration();
    virtual void trace(double time, const CGnTraceMessage &message, const CGnThreadInfo *thread, const char *format,
                       __builtin_va_list arguments) __asm__("FUN_080b5f08");
    virtual void traceAssert(double time, const CGnTraceAssert &assertion, const CGnThreadInfo *thread,
                             const char *format, __builtin_va_list arguments) __asm__("FUN_080b5d7c");
    virtual void traceContext(double time, const CGnTraceContext &context, const CGnThreadInfo *thread,
                              unsigned depth) __asm__("FUN_080b5cc0");
    virtual bool isEnabled(int level) __asm__("FUN_080b5c1c");
    void write(const char *text, unsigned length) __asm__("FUN_080b5c44");

    CMutex m_mutex;
    unsigned m_bufferSize;
};

#endif
