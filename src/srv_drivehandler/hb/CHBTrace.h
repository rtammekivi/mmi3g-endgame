#ifndef CHBTRACE_H
#define CHBTRACE_H

#pragma interface

struct CHBTraceInfo;

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();
    void error(const char *fmt, ...) __asm__("FUN_08050a08");
    void warning(const char *fmt, ...) __asm__("FUN_08050acc");
    void info(const char *fmt, ...) __asm__("FUN_08050b90");
    bool isEnabled(int level) __asm__("FUN_080508c0");

private:
    const CHBTraceInfo *const m_info;
};

#endif
