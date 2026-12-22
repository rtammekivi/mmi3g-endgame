#ifndef GDBCHECK_H
#define GDBCHECK_H

class CGdbCheck {
public:
    CGdbCheck(const CGTraceInfo *info, int level, int line, const char *condition) : m_scope(info), m_check(info, level, line, condition) {}

    CGTraceScope m_scope;
    CGTraceCheck m_check;
};

#define GDB_CHECK(isValid, info, line, condition, arguments) \
    GDB_CHECK_LEVEL(2, isValid, info, line, condition, arguments)

#define GDB_CHECK_LEVEL(level, isValid, info, line, condition, arguments) \
    do { \
        if (!(isValid) && cgIsTraceEnabled(level)) { \
            CGdbCheck check(info, level, line, condition); \
            check.m_check.log arguments; \
        } \
    } while (0)

#endif
