/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fweb */
/* asmtree-syms: _ZTV6CTrace=0x0808b010 _ZN6CTraceD1Ev=0x0804433c _ZN6CTraceD0Ev=0x08044370 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include "CTrace.h"

extern char traceGuard __asm__("d_0809abec");
extern CTrace traceInstance __asm__("d_0809abf4");
extern short tracePoint __asm__("d_080994b0");
extern TraceOut traceOut0 __asm__("d_080994b4");
extern TraceOut traceOut1 __asm__("d_080994b8");
extern TraceOut traceOut2 __asm__("d_080994bc");
extern TraceOut traceOut3 __asm__("d_080994c0");
extern char *__progname;

inline void *operator new(unsigned, void *p) { return p; }

static void traceDestroy() __asm__("FUN_08044354");

CTrace *CTrace::instance()
{
    if (!traceGuard) {
        new (&traceInstance) CTrace;
        traceGuard = 1;
        atexit(traceDestroy);
    }
    return &traceInstance;
}

CTrace::~CTrace()
{
}

static void traceDestroy()
{
    traceInstance.~CTrace();
}

int CTrace::write(int id, int level, const char *fmt, va_list ap)
{
    int ret = -1;
    if (fmt != 0) {
        char *buf = new char[255];
        if (buf != 0) {
            memset(buf, 0, 255);
            vsnprintf(buf, 255, fmt, ap);
            ret = slogf(_SLOG_SETCODE(_SLOGC_3RDPARTY_START + 1, id), level, "%s: %s", __progname, buf);
            delete[] buf;
        }
    }
    return ret;
}

void CTrace::point(int id, int state)
{
    tracePoint = state + id;
}

int CTrace::log(int level, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int r = write(tracePoint, level, fmt, ap);
    va_end(ap);
    return r;
}

void debugCrit(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    traceOut0(fmt, ap);
    va_end(ap);
}

void debugErr(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    traceOut1(fmt, ap);
    va_end(ap);
}

void debugStd(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    traceOut2(fmt, ap);
    va_end(ap);
}

void debugInfo(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    traceOut3(fmt, ap);
    va_end(ap);
}

int traceLevel()
{
    return getTraceLevel(114);
}

void multicoreCritOutput(const char *fmt, va_list ap) __asm__("FUN_08044700");
void multicoreCritOutput(const char *fmt, va_list ap)
{
    unsigned start = getTimeMs();
    multicoreOutput(114, 0, fmt, ap);
    checkTime(start, 2, "Ndr::multicoreCritOutput");
}

void multicoreErrOutput(const char *fmt, va_list ap) __asm__("FUN_08044758");
void multicoreErrOutput(const char *fmt, va_list ap)
{
    unsigned start = getTimeMs();
    multicoreOutput(114, 1, fmt, ap);
    checkTime(start, 2, "Ndr::multicoreErrOutput");
}

void multicoreStdOutput(const char *fmt, va_list ap) __asm__("FUN_080447b0");
void multicoreStdOutput(const char *fmt, va_list ap)
{
    unsigned start = getTimeMs();
    multicoreOutput(114, 2, fmt, ap);
    checkTime(start, 2, "Ndr::multicoreStdOutput");
}

void multicoreInfoOutput(const char *fmt, va_list ap) __asm__("FUN_08044808");
void multicoreInfoOutput(const char *fmt, va_list ap)
{
    unsigned start = getTimeMs();
    multicoreOutput(114, 3, fmt, ap);
    checkTime(start, 2, "Ndr::multicoreInfoOutput");
}

static void consoleOutput0(const char *fmt, va_list ap) __asm__("FUN_08044860");
static void consoleOutput1(const char *fmt, va_list ap) __asm__("FUN_080448c4");
static void consoleOutput2(const char *fmt, va_list ap) __asm__("FUN_0804493c");
static void consoleOutput3(const char *fmt, va_list ap) __asm__("FUN_080449c4");

static void consoleOutput0(const char *fmt, va_list ap)
{
    char buf[512];
    vsnprintf(buf, 511, fmt, ap);
    buf[511] = 0;
    printf("%s", buf);
}

static void consoleOutput1(const char *fmt, va_list ap)
{
    char buf[512];
    if (getTraceLevel(114) > 0) {
        vsnprintf(buf, 511, fmt, ap);
        buf[511] = 0;
        printf("%s", buf);
    }
}

static void consoleOutput2(const char *fmt, va_list ap)
{
    char buf[512];
    if (getTraceLevel(114) > 1) {
        vsnprintf(buf, 511, fmt, ap);
        buf[511] = 0;
        printf("%s", buf);
    }
}

static void consoleOutput3(const char *fmt, va_list ap)
{
    char buf[512];
    if (getTraceLevel(114) > 2) {
        vsnprintf(buf, 511, fmt, ap);
        buf[511] = 0;
        printf("%s", buf);
    }
}

void traceInit()
{
    traceOut0 = consoleOutput0;
    traceOut1 = consoleOutput1;
    traceOut2 = consoleOutput2;
    traceOut3 = consoleOutput3;
}
