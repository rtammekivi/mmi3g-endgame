#ifndef HBLOG_H
#define HBLOG_H

#include <stdarg.h>

#define HB_SLOG_MAJOR 20001
#define HB_SLOG_CODE(minor) ((minor) << 20 | HB_SLOG_MAJOR)

extern char *__progname;
extern unsigned char hb_slog_level __asm__("d_080542c4");

void hb_slogf(int code, int severity, const char *fmt, ...) __asm__("FUN_08050d88");
void hb_vslogf(int code, int severity, const char *fmt, va_list ap) __asm__("FUN_08050e98");
void hb_error(const char *fmt, ...) __asm__("FUN_08050f70");
void hb_warning(const char *fmt, ...) __asm__("FUN_08050fe4");
void hb_info(const char *fmt, ...) __asm__("FUN_08051058");
void hb_process_started(void) __asm__("FUN_080510cc");
void hb_process_terminated(void) __asm__("FUN_080510f8");

#endif
