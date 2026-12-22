#ifndef GDBCHECK_H
#define GDBCHECK_H

#define GDB_CHECK(isValid, info, line, condition, arguments) \
    do { \
        if (!(isValid) && cgIsTraceEnabled(2)) { \
            CGTraceScope scope(info); \
            CGTraceCheck check(info, 2, line, condition); \
            check.log arguments; \
        } \
    } while (0)

#endif
