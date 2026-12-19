/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:                      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
int *__get_errno_ptr(void) __asm__("FUN_0804acc0") __attribute__((const));
void hbSleepMs(int ms) __asm__("FUN_08080784");
int hbSlog(const char *fmt, ...) __asm__("FUN_08048fc4");
static inline int retryErrno(int e)
{
    return e == 4 || e == 11;
}
extern const CHBTraceInfo ti086e7b80 __asm__("d_09cf58a0");
extern const char m1086e7b80[] __asm__("s_095ce990");
extern const char nm086e7b80[] __asm__("s_095ce9a8");
extern const char m2086e7b80[] __asm__("s_095ce9b0");
extern const char m3086e7b80[] __asm__("s_095ce9c8");
extern const char m4086e7b80[] __asm__("s_095ce9ec");
int g086e7b80(int, int) __asm__("FUN_0804b778");
int f086e7b80(int a0, int a1) __asm__("FUN_086e7b80");
int f086e7b80(int a0, int a1)
{
    CHBTrace t(&ti086e7b80);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e7b80, tries, nm086e7b80, err);
            hbSlog(m2086e7b80, tries, nm086e7b80, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e7b80(a0, a1);
        err = *__get_errno_ptr();
    } while (ret == 0 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e7b80, tries);
    if (tries > 99)
        t.error(m4086e7b80, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e7fc8 __asm__("d_09cf58a0");
extern const char m1086e7fc8[] __asm__("s_095ce990");
extern const char nm086e7fc8[] __asm__("s_095cea40");
extern const char m2086e7fc8[] __asm__("s_095ce9b0");
extern const char m3086e7fc8[] __asm__("s_095ce9c8");
extern const char m4086e7fc8[] __asm__("s_095ce9ec");
int g086e7fc8(int) __asm__("FUN_0804cad4");
int f086e7fc8(int a0) __asm__("FUN_086e7fc8");
int f086e7fc8(int a0)
{
    CHBTrace t(&ti086e7fc8);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e7fc8, tries, nm086e7fc8, err);
            hbSlog(m2086e7fc8, tries, nm086e7fc8, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e7fc8(a0);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e7fc8, tries);
    if (tries > 99)
        t.error(m4086e7fc8, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e80f8 __asm__("d_09cf58a0");
extern const char m1086e80f8[] __asm__("s_095ce990");
extern const char nm086e80f8[] __asm__("s_095cea48");
extern const char m2086e80f8[] __asm__("s_095ce9b0");
extern const char m3086e80f8[] __asm__("s_095ce9c8");
extern const char m4086e80f8[] __asm__("s_095ce9ec");
int g086e80f8(int, int) __asm__("FUN_0804a7d4");
int f086e80f8(int a0, int a1) __asm__("FUN_086e80f8");
int f086e80f8(int a0, int a1)
{
    CHBTrace t(&ti086e80f8);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e80f8, tries, nm086e80f8, err);
            hbSlog(m2086e80f8, tries, nm086e80f8, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e80f8(a0, a1);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e80f8, tries);
    if (tries > 99)
        t.error(m4086e80f8, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e822c __asm__("d_09cf58a0");
extern const char m1086e822c[] __asm__("s_095ce990");
extern const char nm086e822c[] __asm__("s_095cea50");
extern const char m2086e822c[] __asm__("s_095ce9b0");
extern const char m3086e822c[] __asm__("s_095ce9c8");
extern const char m4086e822c[] __asm__("s_095ce9ec");
int g086e822c(int) __asm__("FUN_0804b98c");
int f086e822c(int a0) __asm__("FUN_086e822c");
int f086e822c(int a0)
{
    CHBTrace t(&ti086e822c);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e822c, tries, nm086e822c, err);
            hbSlog(m2086e822c, tries, nm086e822c, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e822c(a0);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e822c, tries);
    if (tries > 99)
        t.error(m4086e822c, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e835c __asm__("d_09cf58a0");
extern const char m1086e835c[] __asm__("s_095ce990");
extern const char nm086e835c[] __asm__("s_095cea58");
extern const char m2086e835c[] __asm__("s_095ce9b0");
extern const char m3086e835c[] __asm__("s_095ce9c8");
extern const char m4086e835c[] __asm__("s_095ce9ec");
int g086e835c(int, int, int) __asm__("FUN_0804ab8c");
int f086e835c(int a0, int a1, int a2) __asm__("FUN_086e835c");
int f086e835c(int a0, int a1, int a2)
{
    CHBTrace t(&ti086e835c);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e835c, tries, nm086e835c, err);
            hbSlog(m2086e835c, tries, nm086e835c, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e835c(a0, a1, a2);
        err = *__get_errno_ptr();
    } while (ret != 0 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e835c, tries);
    if (tries > 99)
        t.error(m4086e835c, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e8494 __asm__("d_09cf58a0");
extern const char m1086e8494[] __asm__("s_095ce990");
extern const char nm086e8494[] __asm__("s_095cea60");
extern const char m2086e8494[] __asm__("s_095ce9b0");
extern const char m3086e8494[] __asm__("s_095ce9c8");
extern const char m4086e8494[] __asm__("s_095ce9ec");
int g086e8494(int) __asm__("FUN_0804b8ac");
int f086e8494(int a0) __asm__("FUN_086e8494");
int f086e8494(int a0)
{
    CHBTrace t(&ti086e8494);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e8494, tries, nm086e8494, err);
            hbSlog(m2086e8494, tries, nm086e8494, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e8494(a0);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e8494, tries);
    if (tries > 99)
        t.error(m4086e8494, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e85c4 __asm__("d_09cf58a0");
extern const char m1086e85c4[] __asm__("s_095ce990");
extern const char nm086e85c4[] __asm__("s_095cea68");
extern const char m2086e85c4[] __asm__("s_095ce9b0");
extern const char m3086e85c4[] __asm__("s_095ce9c8");
extern const char m4086e85c4[] __asm__("s_095ce9ec");
int g086e85c4(int) __asm__("FUN_0804a02c");
int f086e85c4(int a0) __asm__("FUN_086e85c4");
int f086e85c4(int a0)
{
    CHBTrace t(&ti086e85c4);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e85c4, tries, nm086e85c4, err);
            hbSlog(m2086e85c4, tries, nm086e85c4, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e85c4(a0);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e85c4, tries);
    if (tries > 99)
        t.error(m4086e85c4, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e8aac __asm__("d_09cf58a0");
extern const char m1086e8aac[] __asm__("s_095ce990");
extern const char nm086e8aac[] __asm__("s_095cea80");
extern const char m2086e8aac[] __asm__("s_095ce9b0");
extern const char m3086e8aac[] __asm__("s_095ce9c8");
extern const char m4086e8aac[] __asm__("s_095ce9ec");
int g086e8aac(int) __asm__("FUN_0804d12c");
int f086e8aac(int a0) __asm__("FUN_086e8aac");
int f086e8aac(int a0)
{
    CHBTrace t(&ti086e8aac);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e8aac, tries, nm086e8aac, err);
            hbSlog(m2086e8aac, tries, nm086e8aac, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e8aac(a0);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e8aac, tries);
    if (tries > 99)
        t.error(m4086e8aac, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e8f84 __asm__("d_09cf58a0");
extern const char m1086e8f84[] __asm__("s_095ce990");
extern const char nm086e8f84[] __asm__("s_095ceb28");
extern const char m2086e8f84[] __asm__("s_095ce9b0");
extern const char m3086e8f84[] __asm__("s_095ce9c8");
extern const char m4086e8f84[] __asm__("s_095ce9ec");
int g086e8f84(int) __asm__("FUN_0804cee0");
int f086e8f84(int a0) __asm__("FUN_086e8f84");
int f086e8f84(int a0)
{
    CHBTrace t(&ti086e8f84);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e8f84, tries, nm086e8f84, err);
            hbSlog(m2086e8f84, tries, nm086e8f84, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e8f84(a0);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e8f84, tries);
    if (tries > 99)
        t.error(m4086e8f84, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e90b4 __asm__("d_09cf58a0");
extern const char m1086e90b4[] __asm__("s_095ce990");
extern const char nm086e90b4[] __asm__("s_095ceb34");
extern const char m2086e90b4[] __asm__("s_095ce9b0");
extern const char m3086e90b4[] __asm__("s_095ce9c8");
extern const char m4086e90b4[] __asm__("s_095ce9ec");
int g086e90b4(int, int) __asm__("FUN_0804a6bc");
int f086e90b4(int a0, int a1) __asm__("FUN_086e90b4");
int f086e90b4(int a0, int a1)
{
    CHBTrace t(&ti086e90b4);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e90b4, tries, nm086e90b4, err);
            hbSlog(m2086e90b4, tries, nm086e90b4, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e90b4(a0, a1);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e90b4, tries);
    if (tries > 99)
        t.error(m4086e90b4, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e91e8 __asm__("d_09cf58a0");
extern const char m1086e91e8[] __asm__("s_095ce990");
extern const char nm086e91e8[] __asm__("s_095ceb40");
extern const char m2086e91e8[] __asm__("s_095ce9b0");
extern const char m3086e91e8[] __asm__("s_095ce9c8");
extern const char m4086e91e8[] __asm__("s_095ce9ec");
int g086e91e8(int, int, int, int, int) __asm__("FUN_08049f30");
int f086e91e8(int a0, int a1, int a2, int a3, int a4) __asm__("FUN_086e91e8");
int f086e91e8(int a0, int a1, int a2, int a3, int a4)
{
    CHBTrace t(&ti086e91e8);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e91e8, tries, nm086e91e8, err);
            hbSlog(m2086e91e8, tries, nm086e91e8, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e91e8(a0, a1, a2, a3, a4);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e91e8, tries);
    if (tries > 99)
        t.error(m4086e91e8, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e932c __asm__("d_09cf58a0");
extern const char m1086e932c[] __asm__("s_095ce990");
extern const char nm086e932c[] __asm__("s_095ceb48");
extern const char m2086e932c[] __asm__("s_095ce9b0");
extern const char m3086e932c[] __asm__("s_095ce9c8");
extern const char m4086e932c[] __asm__("s_095ce9ec");
int g086e932c(int, int, int, int, int, int) __asm__("FUN_0804bc48");
int f086e932c(int a0, int a1, int a2, int a3, int a4, int a5) __asm__("FUN_086e932c");
int f086e932c(int a0, int a1, int a2, int a3, int a4, int a5)
{
    CHBTrace t(&ti086e932c);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e932c, tries, nm086e932c, err);
            hbSlog(m2086e932c, tries, nm086e932c, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e932c(a0, a1, a2, a3, a4, a5);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e932c, tries);
    if (tries > 99)
        t.error(m4086e932c, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e9474 __asm__("d_09cf58a0");
extern const char m1086e9474[] __asm__("s_095ce990");
extern const char nm086e9474[] __asm__("s_095ceb50");
extern const char m2086e9474[] __asm__("s_095ce9b0");
extern const char m3086e9474[] __asm__("s_095ce9c8");
extern const char m4086e9474[] __asm__("s_095ce9ec");
int g086e9474(int, int) __asm__("FUN_0804d110");
int f086e9474(int a0, int a1) __asm__("FUN_086e9474");
int f086e9474(int a0, int a1)
{
    CHBTrace t(&ti086e9474);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e9474, tries, nm086e9474, err);
            hbSlog(m2086e9474, tries, nm086e9474, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e9474(a0, a1);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e9474, tries);
    if (tries > 99)
        t.error(m4086e9474, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e95a8 __asm__("d_09cf58a0");
extern const char m1086e95a8[] __asm__("s_095ce990");
extern const char nm086e95a8[] __asm__("s_095ceb58");
extern const char m2086e95a8[] __asm__("s_095ce9b0");
extern const char m3086e95a8[] __asm__("s_095ce9c8");
extern const char m4086e95a8[] __asm__("s_095ce9ec");
int g086e95a8(int, int) __asm__("FUN_0804a320");
int f086e95a8(int a0, int a1) __asm__("FUN_086e95a8");
int f086e95a8(int a0, int a1)
{
    CHBTrace t(&ti086e95a8);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e95a8, tries, nm086e95a8, err);
            hbSlog(m2086e95a8, tries, nm086e95a8, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e95a8(a0, a1);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e95a8, tries);
    if (tries > 99)
        t.error(m4086e95a8, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e96dc __asm__("d_09cf58a0");
extern const char m1086e96dc[] __asm__("s_095ce990");
extern const char nm086e96dc[] __asm__("s_095ceb60");
extern const char m2086e96dc[] __asm__("s_095ce9b0");
extern const char m3086e96dc[] __asm__("s_095ce9c8");
extern const char m4086e96dc[] __asm__("s_095ce9ec");
int g086e96dc(int, int, int, int, int, int) __asm__("FUN_0804a240");
int f086e96dc(int a0, int a1, int a2, int a3, int a4, int a5) __asm__("FUN_086e96dc");
int f086e96dc(int a0, int a1, int a2, int a3, int a4, int a5)
{
    CHBTrace t(&ti086e96dc);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e96dc, tries, nm086e96dc, err);
            hbSlog(m2086e96dc, tries, nm086e96dc, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e96dc(a0, a1, a2, a3, a4, a5);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e96dc, tries);
    if (tries > 99)
        t.error(m4086e96dc, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e9824 __asm__("d_09cf58a0");
extern const char m1086e9824[] __asm__("s_095ce990");
extern const char nm086e9824[] __asm__("s_095ceb68");
extern const char m2086e9824[] __asm__("s_095ce9b0");
extern const char m3086e9824[] __asm__("s_095ce9c8");
extern const char m4086e9824[] __asm__("s_095ce9ec");
int g086e9824(int, int, int, int, int) __asm__("FUN_0804a79c");
int f086e9824(int a0, int a1, int a2, int a3, int a4) __asm__("FUN_086e9824");
int f086e9824(int a0, int a1, int a2, int a3, int a4)
{
    CHBTrace t(&ti086e9824);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e9824, tries, nm086e9824, err);
            hbSlog(m2086e9824, tries, nm086e9824, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e9824(a0, a1, a2, a3, a4);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e9824, tries);
    if (tries > 99)
        t.error(m4086e9824, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e9968 __asm__("d_09cf58a0");
extern const char m1086e9968[] __asm__("s_095ce990");
extern const char nm086e9968[] __asm__("s_095ceb78");
extern const char m2086e9968[] __asm__("s_095ce9b0");
extern const char m3086e9968[] __asm__("s_095ce9c8");
extern const char m4086e9968[] __asm__("s_095ce9ec");
int g086e9968(int, int) __asm__("FUN_08049344");
int f086e9968(int a0, int a1) __asm__("FUN_086e9968");
int f086e9968(int a0, int a1)
{
    CHBTrace t(&ti086e9968);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e9968, tries, nm086e9968, err);
            hbSlog(m2086e9968, tries, nm086e9968, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e9968(a0, a1);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e9968, tries);
    if (tries > 99)
        t.error(m4086e9968, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e9a9c __asm__("d_09cf58a0");
extern const char m1086e9a9c[] __asm__("s_095ce990");
extern const char nm086e9a9c[] __asm__("s_095ceb80");
extern const char m2086e9a9c[] __asm__("s_095ce9b0");
extern const char m3086e9a9c[] __asm__("s_095ce9c8");
extern const char m4086e9a9c[] __asm__("s_095ce9ec");
int g086e9a9c(int, int) __asm__("FUN_0804c55c");
int f086e9a9c(int a0, int a1) __asm__("FUN_086e9a9c");
int f086e9a9c(int a0, int a1)
{
    CHBTrace t(&ti086e9a9c);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e9a9c, tries, nm086e9a9c, err);
            hbSlog(m2086e9a9c, tries, nm086e9a9c, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e9a9c(a0, a1);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e9a9c, tries);
    if (tries > 99)
        t.error(m4086e9a9c, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086e9ffc __asm__("d_09cf58a0");
extern const char m1086e9ffc[] __asm__("s_095ce990");
extern const char nm086e9ffc[] __asm__("s_095cebd0");
extern const char m2086e9ffc[] __asm__("s_095ce9b0");
extern const char m3086e9ffc[] __asm__("s_095ce9c8");
extern const char m4086e9ffc[] __asm__("s_095ce9ec");
int g086e9ffc(int) __asm__("FUN_0804aae4");
int f086e9ffc(int a0) __asm__("FUN_086e9ffc");
int f086e9ffc(int a0)
{
    CHBTrace t(&ti086e9ffc);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086e9ffc, tries, nm086e9ffc, err);
            hbSlog(m2086e9ffc, tries, nm086e9ffc, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086e9ffc(a0);
        err = *__get_errno_ptr();
    } while (ret == -1 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086e9ffc, tries);
    if (tries > 99)
        t.error(m4086e9ffc, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086ea12c __asm__("d_09cf58a0");
extern const char m1086ea12c[] __asm__("s_095ce990");
extern const char nm086ea12c[] __asm__("s_095cebd8");
extern const char m2086ea12c[] __asm__("s_095ce9b0");
extern const char m3086ea12c[] __asm__("s_095ce9c8");
extern const char m4086ea12c[] __asm__("s_095ce9ec");
int g086ea12c(int) __asm__("FUN_08049c04");
int f086ea12c(int a0) __asm__("FUN_086ea12c");
int f086ea12c(int a0)
{
    CHBTrace t(&ti086ea12c);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086ea12c, tries, nm086ea12c, err);
            hbSlog(m2086ea12c, tries, nm086ea12c, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086ea12c(a0);
        err = *__get_errno_ptr();
    } while (ret != 0 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086ea12c, tries);
    if (tries > 99)
        t.error(m4086ea12c, tries);
    *__get_errno_ptr() = err;
    return ret;
}

extern const CHBTraceInfo ti086ea25c __asm__("d_09cf58a0");
extern const char m1086ea25c[] __asm__("s_095ce990");
extern const char nm086ea25c[] __asm__("s_095cebe0");
extern const char m2086ea25c[] __asm__("s_095ce9b0");
extern const char m3086ea25c[] __asm__("s_095ce9c8");
extern const char m4086ea25c[] __asm__("s_095ce9ec");
int g086ea25c(int, int) __asm__("FUN_0804a534");
int f086ea25c(int a0, int a1) __asm__("FUN_086ea25c");
int f086ea25c(int a0, int a1)
{
    CHBTrace t(&ti086ea25c);
    int tries = 0;
    int err = 0;
    int ret;
    do {
        if (tries > 0 && tries % 10 == 0)
            hbSleepMs(100);
        if (tries > 0 && tries % 10 == 0) {
            t.info(m1086ea25c, tries, nm086ea25c, err);
            hbSlog(m2086ea25c, tries, nm086ea25c, err);
            *__get_errno_ptr() = err;
        }
        tries++;
        *__get_errno_ptr() = 0;
        ret = g086ea25c(a0, a1);
        err = *__get_errno_ptr();
    } while (ret != 0 && retryErrno(err) && tries < 100);
    if (tries > 1 && tries < 100)
        t.info(m3086ea25c, tries);
    if (tries > 99)
        t.error(m4086ea25c, tries);
    *__get_errno_ptr() = err;
    return ret;
}
