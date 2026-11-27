

















#ifndef __SLOG_H_INCLUDED
#define __SLOG_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#define _SLOG_SHUTDOWN  0
#define _SLOG_CRITICAL  1
#define _SLOG_ERROR     2
#define _SLOG_WARNING   3
#define _SLOG_NOTICE    4
#define _SLOG_INFO      5
#define _SLOG_DEBUG1    6
#define _SLOG_DEBUG2    7

#define _SLOG_SEVMAXVAL 0x7











#define _SLOG_HDRINTS               3
#define _SLOG_GETSEC(op)            (op)
#define _SLOG_GETCOUNT(op)          (((op) >> 16) & 0xff)
#define _SLOG_GETTEXT(op)           ((op) & 0x8)
#define _SLOG_TEXTBIT               0x8
#define _SLOG_GETSEVERITY(op)       ((op) & 0x7)
#define _SLOG_GETMINOR(op)          (((op) >> 20) & 0xfff)
#define _SLOG_GETMAJOR(op)          ((op) & 0xfffff)
#define _SLOG_SETCODE(ma, mi)       ((ma) | ((mi) << 20))

#define _SLOG_MAXSIZE                ((0xff+3-1)*sizeof(int))

__BEGIN_DECLS

int slogb(int code, int severity, void *data, int size);
int vslogf(int code, int severity, const char *fmt, __va_list __arg ) __attribute__((format (printf, 3, 0)));
int slogf(int code, int severity, const char *fmt, ...) __attribute__((format (printf, 3, 4)));
int slogi(int code, int severity, int nargs, ...);
extern int _slogfd;

__END_DECLS

#endif


