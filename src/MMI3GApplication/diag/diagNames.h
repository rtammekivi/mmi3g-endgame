#ifndef DIAGNAMES_H
#define DIAGNAMES_H

enum EDiagTraceMode {
    DIAG_TRACE_OFF = 0,
    DIAG_TRACE_SHORT = 1
};

extern unsigned char diagTraceMode __asm__("d_09a5cbb9");

const char *diagOperationName(unsigned operation) __asm__("FUN_08fd3f44");
const char *diagTypeName(unsigned type) __asm__("FUN_08fd4060");

#endif
