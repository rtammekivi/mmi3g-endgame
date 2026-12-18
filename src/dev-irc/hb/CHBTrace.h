#ifndef CHBTRACE_H
#define CHBTRACE_H

#pragma interface

struct CHBTraceInfo;

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();
    void error(const char *fmt, ...) __asm__("FUN_08068a7c");
    void info(const char *fmt, ...) __asm__("FUN_08068b40");
    bool isEnabled(int level) __asm__("FUN_08068934");

private:
    const CHBTraceInfo *const m_info;
};

#endif
