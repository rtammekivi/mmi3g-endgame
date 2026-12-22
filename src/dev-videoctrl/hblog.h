#ifndef HBLOG_H
#define HBLOG_H

#include <stdarg.h>

#define HB_SLOG_MAJOR 20001
#define HB_SLOG_CODE(minor) ((minor) << 20 | HB_SLOG_MAJOR)

extern char *__progname;
extern unsigned char hb_slog_level __asm__("d_08048384");

void hb_slogi(int code, int severity, int nargs, ...) __asm__("FUN_080417e0");
void hb_slogb(int code, int severity, void *data, int size) __asm__("FUN_08041880");
void hb_slogf(int code, int severity, const char *fmt, ...) __asm__("FUN_080418e0");
void hb_vslogf(int code, int severity, const char *fmt, va_list ap) __asm__("FUN_08041a20");
void hb_error(const char *fmt, ...) __asm__("FUN_08041b20");
void hb_warning(const char *fmt, ...) __asm__("FUN_08041ba0");
void hb_info(const char *fmt, ...) __asm__("FUN_08041c20");
void hb_process_started(void) __asm__("FUN_08041ca0");
void hb_process_terminated(void) __asm__("FUN_08041ce0");

#endif
