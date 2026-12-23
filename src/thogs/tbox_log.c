/* cflags: -Os -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _tbox_log=0x08042d40 _tbox_log_severity=0x08042dcc vslogf=0x08044fe0 */
#include <stdarg.h>
#include <string.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include "tbox_log.h"

void _tbox_log(const char *format, ...)
{
    va_list args;

    memset(&args, 0, sizeof(args));
    va_start(args, format);
    vslogf(20000, _SLOG_DEBUG1, format, args);
    va_end(args);
}

void _tbox_log_severity(int severity, const char *format, ...)
{
    va_list args;

    memset(&args, 0, sizeof(args));
    va_start(args, format);
    vslogf(20000, severity, format, args);
    va_end(args);
}
