#ifndef CHBLOGGER_H
#define CHBLOGGER_H

#include "CHBString.h"

class CHBLogger {
public:
    CHBLogger(const CHBString &name, int console);
    ~CHBLogger();
    void fatal(int level, const char *fmt, ...) __asm__("FUN_08df1b14");
    void error(int level, const char *fmt, ...) __asm__("FUN_08df1bbc");
    void error(unsigned level, const char *fmt, ...) __asm__("FUN_08df1c64");
    void warning(int level, const char *fmt, ...) __asm__("FUN_08df1d08");
    void warning(unsigned level, const char *fmt, ...) __asm__("FUN_08df1db0");
    void info(int level, const char *fmt, ...) __asm__("FUN_08df1e54");
    void info(unsigned level, const char *fmt, ...) __asm__("FUN_08df1efc");

private:
    enum EKind { KIND_INFO, KIND_WARNING, KIND_ERROR, KIND_FATAL, KIND_ASSERT };
    void write(unsigned level, EKind kind, const char *fmt, __builtin_va_list ap) __asm__("FUN_08df18c4");

    CHBString m_name;
    char m_console;
    unsigned m_time;
};

#endif
