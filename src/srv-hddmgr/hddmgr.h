#ifndef HDDMGR_H
#define HDDMGR_H

#include <time.h>

#define HDDMGR_SLOG_MAJOR 20002
#define HDDMGR_SLOG_CODE(minor) ((((minor) + 400) << 20) | HDDMGR_SLOG_MAJOR)

time_t getTimestamp(void) __asm__("FUN_08050f78");
time_t loadTimestamp(void) __asm__("FUN_08050f90");
void hddMgrLogError(int minor, const char *fmt, ...) __asm__("FUN_08050fec");
void hddMgrLogWarning(int minor, const char *fmt, ...) __asm__("FUN_08051070");
void hddMgrLogInfo(int minor, const char *fmt, ...) __asm__("FUN_080510f4");

#endif
