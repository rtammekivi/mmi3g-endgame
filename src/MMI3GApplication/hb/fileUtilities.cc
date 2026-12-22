/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

enum { OPEN_READ = 0, OPEN_CREATE = 769, FILE_MODE = 438, BUFFER_SIZE = 512 };

extern "C" int *__get_errno_ptr() __asm__("FUN_0804acc0");
extern "C" int openFile(const char *name, int flags, ...) __asm__("FUN_0804cc5c");
extern "C" int closeFile(int file) __asm__("FUN_0804d12c");
extern "C" int readFile(int file, void *data, unsigned size) __asm__("FUN_0804af98");
extern "C" int writeFile(int file, const void *data, unsigned size) __asm__("FUN_0804a72c");
extern "C" const char *errorText(int error) __asm__("FUN_080491bc");

bool touchFile(const char *name) __asm__("FUN_085d0a90");
bool copyFile(const char *from, const char *to) __asm__("FUN_085d0b34");

extern const CHBTraceInfo traceTouch __asm__("d_09ce1774");
extern const CHBTraceInfo traceCopy __asm__("d_09ce1768");
extern const char sTouchError[] __asm__("s_0958b7e0");
extern const char sCopyError[] __asm__("s_0958b800");

bool touchFile(const char *name)
{
    int error = 0;
    CHBTrace trace(&traceTouch);
    int file = openFile(name, OPEN_CREATE, FILE_MODE);
    if (file < 0)
        error = *__get_errno_ptr();
    else if (closeFile(file))
        error = *__get_errno_ptr();
    if (error) {
        trace.error(sTouchError, error, errorText(error));
        return false;
    }
    return true;
}

bool copyFile(const char *from, const char *to)
{
    int error = 0;
    int target = -1;
    CHBTrace trace(&traceCopy);
    int source = openFile(from, OPEN_READ);
    if (source >= 0 && (target = openFile(to, OPEN_CREATE, FILE_MODE)) >= 0) {
        char buffer[BUFFER_SIZE];
        int count;
        while ((count = readFile(source, buffer, BUFFER_SIZE)) > 0) {
            if (writeFile(target, buffer, count) != count) {
                error = *__get_errno_ptr();
                break;
            }
        }
    } else {
        error = *__get_errno_ptr();
    }
    if (error > 0)
        trace.error(sCopyError, error, errorText(*__get_errno_ptr()));
    if (target >= 0 && closeFile(target)) {
        error = *__get_errno_ptr();
        trace.error(sCopyError, error, errorText(error));
    }
    if (source >= 0 && closeFile(source)) {
        error = *__get_errno_ptr();
        trace.error(sCopyError, error, errorText(error));
    }
    return error == 0;
}
