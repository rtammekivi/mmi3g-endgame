#include <stdio.h>
#include <stdarg.h>
#include <sys/slog.h>

extern int pci_verbose __asm__("d_0805243c");

int pci_slogf(int opcode, int severity, const char *fmt, ...)
{
    va_list ap;
    int ret;

    if (pci_verbose > 4) {
        va_start(ap, fmt);
        vfprintf(stderr, fmt, ap);
        va_end(ap);
        fputc('\n', stderr);
    }
    va_start(ap, fmt);
    ret = vslogf(opcode, severity, fmt, ap);
    va_end(ap);
    return ret;
}
