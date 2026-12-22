/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c open=0x0804cc5c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c printf=0x08048fc4 devctl=0x0804acdc opendir=0x0804ba88 access=0x0804c620 write=0x0804a72c read=0x0804af98 fwrite=0x0804c5e8 fread=0x0804b5d4 ferror=0x0804ae10 unlink=0x0804b1e4 lseek=0x0804a17c _unlink=0x0804b1e4 */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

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

extern const char s_unlink[] __asm__("s_095cea78");
extern const char s_write[] __asm__("s_095cebc8");
extern const char s_read[] __asm__("s_095ceb9c");
extern const char s_readBefore[] __asm__("s_095ceb90");
extern const char s_readAfter[] __asm__("s_095ceba4");
extern const char s_readReturns[] __asm__("s_095cebb4");
extern const char s_fwrite[] __asm__("s_095cea38");
extern const char s_fread[] __asm__("s_095cea30");
extern const char s_retryFile[] __asm__("s_095cea18");
extern const char s_open[] __asm__("s_095cea70");
extern const char s_lseek[] __asm__("s_095ceb88");

extern "C" {
int printf(const char *format, ...);
int devctl(int fd, int code, void *data, unsigned size, int *info);
int access(const char *name, int mode);
int open(const char *name, int flags, ...);
int unlink(const char *name);
int write(int fd, const void *data, unsigned size);
int read(int fd, void *data, unsigned size);
unsigned fwrite(const void *data, unsigned size, unsigned count, void *stream);
unsigned fread(void *data, unsigned size, unsigned count, void *stream);
int ferror(void *stream);
int lseek(int fd, int offset, int origin);
}

int *errnoAddress() __asm__("FUN_0804acc0");
void sleepMilliseconds(int time) __asm__("FUN_08080784");

CASWDLString physicalName(const char *name) __asm__("FUN_086ec2c8");
int openFile(const char *name, int flags, int mode) __asm__("FUN_086e86f4");
int unlinkFile(const char *name) __asm__("FUN_086e893c");
int writeFile(int fd, const char *data, int size) __asm__("FUN_086e9e94");
int readFile(int fd, char *data, int size) __asm__("FUN_086e9d08");
unsigned writeStream(const char *data, unsigned size, unsigned count, void *stream) __asm__("FUN_086e7e40");
unsigned readStream(char *data, unsigned size, unsigned count, void *stream) __asm__("FUN_086e7cb4");
int seekFile(int fd, int offset, int origin) __asm__("FUN_086e9bd0");

#define errno (*errnoAddress())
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

int unlinkFile(const char *name)
{
    int error = 0;
    CHBTrace trace(&s_retryTrace);
    CHBString path(physicalName(name).text());
    int tries = 0;
    int result;
    do {
        if (tries > 0) {
            if (!(tries % 10))
                sleepMilliseconds(100);
            if (!(tries % 10)) {
                trace.info(s_retry, tries, s_unlink, error);
                printf(s_retryLine, tries, s_unlink, error);
                *errnoAddress() = error;
            }
        }
        tries++;
        int *code = errnoAddress();
        *code = 0;
        result = unlink(path.c_str());
        error = *code;
        if (!result)
            break;
        int isInterrupted = error == 4 || error == 11;
        if (!isInterrupted)
            break;
    } while (tries <= 99);
    if (tries > 1 && tries <= 99)
        trace.info(s_handled, tries);
    if (tries > 99)
        trace.error(s_gaveUp, tries);
    *errnoAddress() = error;
    return result;
}

int seekFile(int fd, int offset, int origin)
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
                trace.info(s_retry, tries, s_lseek, error);
                printf(s_retryLine, tries, s_lseek, error);
                *errnoAddress() = error;
            }
        }
        tries++;
        int *code = errnoAddress();
        *code = 0;
        result = lseek(fd, offset, origin);
        error = *code;
        if (result != -1)
            break;
        int isInterrupted = error == 4 || error == 11;
        if (!isInterrupted)
            break;
    } while (tries <= 99);
    if (tries > 1 && tries <= 99)
        trace.info(s_handled, tries);
    if (tries > 99)
        trace.error(s_gaveUp, tries);
    *errnoAddress() = error;
    return result;
}

int writeFile(int fd, const char *data, int size)
{
    CHBTrace trace(&s_retryTrace);
    int total = 0;
    int result;
    for (;;) {
        int tries = 0;
        int error = 0;
        do {
            if (tries > 0) {
                if (!(tries % 10))
                    sleepMilliseconds(100);
                if (!(tries % 10)) {
                    trace.info(s_retry, tries, s_write, error);
                    printf(s_retryLine, tries, s_write, error);
                    *errnoAddress() = error;
                }
            }
            tries++;
            int *code = errnoAddress();
            *code = 0;
            result = write(fd, data + total, size - total);
            error = *code;
            if (result != -1)
                break;
            int isInterrupted = error == 4 || error == 11;
            if (!isInterrupted)
                break;
        } while (tries <= 99);
        if (tries > 1 && tries <= 99)
            trace.info(s_handled, tries);
        if (tries > 99)
            trace.error(s_gaveUp, tries);
        *errnoAddress() = error;
        if (result > 0)
            total += result;
        int isMore = result > 0 && size != total;
        if (!isMore)
            break;
    }
    int written;
    if (total)
        written = total;
    else
        written = result;
    return written;
}

int readFile(int fd, char *data, int size)
{
    CHBTrace trace(&s_retryTrace);
    int total = 0;
    int result;
    for (;;) {
        trace.info(s_readBefore);
        int tries = 0;
        int error = 0;
        do {
            if (tries > 0) {
                if (!(tries % 10))
                    sleepMilliseconds(100);
                if (!(tries % 10)) {
                    trace.info(s_retry, tries, s_read, error);
                    printf(s_retryLine, tries, s_read, error);
                    *errnoAddress() = error;
                }
            }
            tries++;
            int *code = errnoAddress();
            *code = 0;
            result = read(fd, data + total, size - total);
            error = *code;
            if (result != -1)
                break;
            int isInterrupted = error == 4 || error == 11;
            if (!isInterrupted)
                break;
        } while (tries <= 99);
        if (tries > 1 && tries <= 99)
            trace.info(s_handled, tries);
        if (tries > 99)
            trace.error(s_gaveUp, tries);
        *errnoAddress() = error;
        trace.info(s_readAfter, result);
        if (result > 0)
            total += result;
        int isMore = result > 0 && size != total;
        if (!isMore)
            break;
    }
    int written;
    if (total)
        written = total;
    else
        written = result;
    trace.info(s_readReturns, written);
    return written;
}


unsigned writeStream(const char *data, unsigned size, unsigned count, void *stream)
{
    CHBTrace trace(&s_retryTrace);
    if (size != 1)
        hbAssertFailed(164, s_retryFile);
    unsigned total = 0;
    unsigned result;
    for (;;) {
        int tries = 0;
        int error = 0;
        do {
            if (tries > 0) {
                if (!(tries % 10))
                    sleepMilliseconds(100);
                if (!(tries % 10)) {
                    trace.info(s_retry, tries, s_fwrite, error);
                    printf(s_retryLine, tries, s_fwrite, error);
                    *errnoAddress() = error;
                }
            }
            tries++;
            int *code = errnoAddress();
            *code = 0;
            unsigned remaining = count - total;
            result = fwrite(data + total, size, remaining, stream);
            error = *code;
            if (result >= remaining)
                break;
            int isInterrupted = error == 4 || error == 11;
            if (!isInterrupted)
                break;
        } while (tries <= 99);
        if (tries > 1 && tries <= 99)
            trace.info(s_handled, tries);
        if (tries > 99)
            trace.error(s_gaveUp, tries);
        *errnoAddress() = error;
        if (result)
            total += result;
        int isMore = result && count != total;
        if (!isMore)
            break;
    }
    return total ? total : result;
}

unsigned readStream(char *data, unsigned size, unsigned count, void *stream)
{
    CHBTrace trace(&s_retryTrace);
    if (size != 1)
        hbAssertFailed(127, s_retryFile);
    int total = 0;
    unsigned result;
    for (;;) {
        int tries = 0;
        int error = 0;
        do {
            if (tries > 0) {
                if (!(tries % 10))
                    sleepMilliseconds(100);
                if (!(tries % 10)) {
                    trace.info(s_retry, tries, s_fread, error);
                    printf(s_retryLine, tries, s_fread, error);
                    *errnoAddress() = error;
                }
            }
            tries++;
            int *code = errnoAddress();
            *code = 0;
            result = fread(data + total, size, count - total, stream);
            error = *code;
            if (!ferror(stream))
                break;
            int isInterrupted = *code == 4 || *code == 11;
            if (!isInterrupted)
                break;
        } while (tries <= 99);
        if (tries > 1 && tries <= 99)
            trace.info(s_handled, tries);
        if (tries > 99)
            trace.error(s_gaveUp, tries);
        *errnoAddress() = error;
        if (result)
            total += result;
        int isMore = result && count != total;
        if (!isMore)
            break;
    }
    return total ? total : result;
}

int openFile(const char *name, int flags, int mode)
{
    CHBTrace trace(&s_retryTrace);
    CASWDLString path = physicalName(name);
    int result;
    int isCreating = (flags >> 8) & 1;
    if (isCreating) {
        int tries = 0;
        int error = 0;
        do {
            if (tries > 0) {
                if (!(tries % 10))
                    sleepMilliseconds(100);
                if (!(tries % 10)) {
                    trace.info(s_retry, tries, s_open, error);
                    printf(s_retryLine, tries, s_open, error);
                    *errnoAddress() = error;
                }
            }
            tries++;
            int *code = errnoAddress();
            *code = 0;
            result = open(path.c_str(), flags, mode);
            error = *code;
            if (result != -1)
                break;
            int isInterrupted = error == 4 || error == 11;
            if (!isInterrupted)
                break;
        } while (tries <= 99);
        if (tries > 1 && tries <= 99)
            trace.info(s_handled, tries);
        if (tries > 99)
            trace.error(s_gaveUp, tries);
        *errnoAddress() = error;
    } else {
        if (mode)
            hbAssertFailed(285, s_retryFile);
        int tries = 0;
        int error = 0;
        do {
            if (tries > 0) {
                if (!(tries % 10))
                    sleepMilliseconds(100);
                if (!(tries % 10)) {
                    trace.info(s_retry, tries, s_open, error);
                    printf(s_retryLine, tries, s_open, error);
                    *errnoAddress() = error;
                }
            }
            tries++;
            int *code = errnoAddress();
            *code = 0;
            result = open(path.c_str(), flags);
            error = *code;
            if (result != -1)
                break;
            int isInterrupted = error == 4 || error == 11;
            if (!isInterrupted)
                break;
        } while (tries <= 99);
        if (tries > 1 && tries <= 99)
            trace.info(s_handled, tries);
        if (tries > 99)
            trace.error(s_gaveUp, tries);
        *errnoAddress() = error;
    }
    return result;
}
