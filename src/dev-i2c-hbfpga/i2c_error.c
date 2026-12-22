#include <stdarg.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>

int i2c_error(const char *fmt, ...)
{
    va_list ap;
    int ret;

    va_start(ap, fmt);
    ret = vslogf(6, _SLOG_ERROR, fmt, ap);
    va_end(ap);
    return ret;
}
