/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c printf=0x08048fc4 devctl=0x0804acdc opendir=0x0804ba88 access=0x0804c620 _unlink=0x0804b1e4 */
#include "CASWDLString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_retryTrace __asm__("d_09cf58a0");
extern const char s_devctlRetry[] __asm__("s_095cea88");
extern const char s_devctlHandled[] __asm__("s_095ceaac");
extern const char s_devctlGaveUp[] __asm__("s_095ceac8");
extern const char s_retry[] __asm__("s_095ce990");
extern const char s_retryLine[] __asm__("s_095ce9b0");
extern const char s_handled[] __asm__("s_095ce9c8");
extern const char s_gaveUp[] __asm__("s_095ce9ec");
extern const char s_access[] __asm__("s_095ceaf8");
extern const char s_accessFailed[] __asm__("s_095ceb00");

extern "C" {
int printf(const char *format, ...);
int devctl(int fd, int code, void *data, unsigned size, int *info);
int access(const char *name, int mode);
}

int *errnoAddress() __asm__("FUN_0804acc0");
void sleepMilliseconds(int time) __asm__("FUN_08080784");

int sendControl(int fd, int code, void *data, unsigned size, int *info) __asm__("FUN_086e8bdc");
int accessFile(const char *name, int mode, int isTraced) __asm__("FUN_086e8cf8");

int sendControl(int fd, int code, void *data, unsigned size, int *info)
{
    CHBTrace trace(&s_retryTrace);
    int tries = 0;
    int result;
    do {
        *errnoAddress() = 0;
        if (tries > 0) {
            if (tries % 25 == 0)
                sleepMilliseconds(10);
            if (tries % 50 == 0)
                trace.info(s_devctlRetry, tries);
        }
        result = devctl(fd, code, data, size, info);
        tries++;
        if (!result)
            break;
        int isInterrupted = result == 4 || result == 11;
        if (!isInterrupted)
            break;
    } while (tries <= 99);
    if (tries > 1 && tries <= 99)
        trace.info(s_devctlHandled, tries);
    if (tries > 99)
        trace.error(s_devctlGaveUp, tries);
    return result;
}

int accessFile(const char *name, int mode, int isTraced)
{
    int tries = 0;
    int error = 0;
    CHBTrace trace(&s_retryTrace);
    int result;
    do {
        if (tries > 0) {
            if (!(tries % 10))
                sleepMilliseconds(100);
            if (!(tries % 10)) {
                trace.info(s_retry, tries, s_access, error);
                printf(s_retryLine, tries, s_access, error);
                *errnoAddress() = error;
            }
        }
        tries++;
        int *code = errnoAddress();
        *code = 0;
        result = access(name, mode);
        error = *code;
        if (result != -1)
            break;
        int isInterrupted = error == 4 || error == 11 || error == 6;
        if (!isInterrupted)
            break;
    } while (tries <= 99);
    if (tries > 1 && tries <= 99)
        trace.info(s_handled, tries);
    if (tries > 99)
        trace.error(s_gaveUp, tries);
    *errnoAddress() = error;
    if (isTraced) {
        if (result)
            trace.info(s_accessFailed, name, result, error);
    }
    return result;
}
