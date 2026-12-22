#ifndef GDBCHECK_H
#define GDBCHECK_H

#define GDB_CHECK(isValid, info, line, condition, arguments) \
    GDB_CHECK_LEVEL(2, isValid, info, line, condition, arguments)

#define GDB_CHECK_LEVEL(level, isValid, info, line, condition, arguments) \
    do { \
        if (!(isValid) && cgIsTraceEnabled(level)) { \
            CGTraceScope scope(info); \
            CGTraceCheck check(info, level, line, condition); \
            check.log arguments; \
        } \
    } while (0)

#endif
