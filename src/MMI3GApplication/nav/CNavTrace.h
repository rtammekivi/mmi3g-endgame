#ifndef CNAVTRACE_H
#define CNAVTRACE_H

class CNavTraceChannel;

void navTrace(const CNavTraceChannel &channel, const char *format, ...) __asm__("FUN_08e832b0");

extern const CNavTraceChannel guidedTourTrace __asm__("d_09bde0e4");
extern const CNavTraceChannel jobTrace __asm__("d_09b9e6cc");
extern const CNavTraceChannel ndlTrace __asm__("d_09bf0020");
extern const CNavTraceChannel scoutErrorTrace __asm__("d_09c41624");
extern const CNavTraceChannel scoutOptionTrace __asm__("d_09c41614");
extern const CNavTraceChannel wayTrace __asm__("d_09b0dac8");
extern const CNavTraceChannel wayWarningTrace __asm__("d_09b0dad8");
extern const CNavTraceChannel wayErrorTrace __asm__("d_09b0dae8");

extern const CNavTraceChannel gtmFileTrace __asm__("d_09bde0d4");
extern const CNavTraceChannel ndlErrorTrace __asm__("d_09bf0000");

#endif
