#ifndef LVM_SLOG_H
#define LVM_SLOG_H

#include <stdarg.h>

#define LVM_SLOG_CODE 20001
#define LVM_SLOG_STARTED 0x100000
#define LVM_SLOG_TERMINATED 0x200000
#define LVM_SLOG_SIGNAL 0x800000

void lvm_slogb(int code, int severity, void *data, int size) __asm__("FUN_08063b60");
void lvm_slogi(int code, int severity, int count, ...) __asm__("FUN_08063ac0");
void lvm_slog(int code, int severity, const char *fmt, ...) __asm__("FUN_08063bc0");
void lvm_vslog(int code, int severity, const char *fmt, va_list ap) __asm__("FUN_08063d00");
void lvm_slog_error(const char *fmt, ...) __asm__("FUN_08063e00");
void lvm_slog_warning(const char *fmt, ...) __asm__("FUN_08063e80");
void lvm_slog_info(const char *fmt, ...) __asm__("FUN_08063f00");
void lvm_slog_started(void) __asm__("FUN_08063f80");
void lvm_slog_terminated(void) __asm__("FUN_08063fc0");

#endif
