/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBEZPlusFile.h"
#include "CHBTrace.h"

extern const char s_open[] __asm__("s_094f48cc");
extern const char s_created[] __asm__("s_094f48f0");
extern const char s_opened[] __asm__("s_094f4924");
extern const char s_directory[] __asm__("s_094f4958");
extern const char s_delete[] __asm__("s_094f4a24");
extern const char s_deleteError[] __asm__("s_094f4a38");

extern const CHBTraceInfo traceFile __asm__("d_09cd9c10");

struct CBrowserFileStatus {
    int m_0[11];
    unsigned m_mode;
    int m_48[6];
};

int openFile(const char *name, int mode, ...) __asm__("FUN_0804cc5c");
int fstat(int file, CBrowserFileStatus *status) __asm__("FUN_0804a7d4");
int closeFile(int file) __asm__("FUN_0804d12c");
int removeFile(const char *name) __asm__("FUN_08049c04");

int CHBEZPlusFile::open(const char *name, int flags)
{
    CHBTrace trace(&traceFile);
    trace.info(s_open, name, flags);
    int mode = 0;
    if (flags == 3)
        mode = 2;
    else if ((flags & Write) != 0)
        mode = 1;
    if ((flags & Create) != 0)
        mode |= 0x100;
    if ((flags & Truncate) != 0)
        mode |= 0x200;
    if ((flags & Exclusive) != 0)
        mode |= 0x400;
    int file;
    if ((mode & 0x100) != 0) {
        file = openFile(name, mode, 0600);
        trace.info(s_created, file, mode);
    } else {
        file = openFile(name, mode);
        trace.info(s_opened, file, mode);
    }
    CBrowserFileStatus status;
    if (file >= 0 && fstat(file, &status) == 0 && (status.m_mode & 0xf000) == 0x4000) {
        trace.info(s_directory, name);
        closeFile(file);
        return -1;
    }
    return file;
}

int CHBEZPlusFile::remove(const char *name)
{
    CHBTrace trace(&traceFile);
    trace.info(s_delete, name);
    int error = removeFile(name);
    int result = 0;
    if (error) {
        result = -1;
        trace.warning(s_deleteError);
    }
    return result;
}
