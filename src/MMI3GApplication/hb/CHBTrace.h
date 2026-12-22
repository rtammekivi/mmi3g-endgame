#ifndef CHBTRACE_H
#define CHBTRACE_H

#pragma interface

struct CHBTraceInfo;

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();
    void critical(const char *fmt, ...) __asm__("FUN_08079a2c");
    void alert(const char *fmt, ...) __asm__("FUN_08079ae4");
    void error(const char *fmt, ...) __asm__("FUN_08079c54");
    void warning(const char *fmt, ...) __asm__("FUN_08079d18");
    void info(const char *fmt, ...) __asm__("FUN_08079ddc");
    void notice(const char *fmt, ...) __asm__("FUN_08079ae4");
    bool isEnabled(int level) __asm__("FUN_080796b0");
    void debug(const char *fmt, ...) __asm__("FUN_08079b9c");

private:
    const CHBTraceInfo *const m_info;
};

#endif
