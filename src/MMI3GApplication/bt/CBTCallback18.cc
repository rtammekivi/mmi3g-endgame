/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace0881edc4 __asm__("d_09cfc828");
extern const char tbl0881edc4[] __asm__("d_09cfc794");
extern const char key0881edc4[] __asm__("d_09cfc784");
extern const char msgA0881edc4[] __asm__("s_096573e4");
extern const char msgB0881edc4[] __asm__("s_096573b4");
extern const char tbl0881ec04[] __asm__("d_09cfc80c");
extern const char keyA0881ec04[] __asm__("d_09cfc7fc");
extern const char keyB0881ec04[] __asm__("d_09cfc7ec");
extern const char msg0881ec04[] __asm__("s_09657398");
extern const char tbl0881ece0[] __asm__("d_09cfc7d0");
extern const char keyA0881ece0[] __asm__("d_09cfc7c0");
extern const char keyB0881ece0[] __asm__("d_09cfc7b0");
extern const char msg0881ece0[] __asm__("s_096573c8");
extern const char tbl0881ee84[] __asm__("d_09cfc768");
extern const char keyA0881ee84[] __asm__("d_09cfc758");
extern const char keyB0881ee84[] __asm__("d_09cfc748");
extern const char msg0881ee84[] __asm__("s_096573fc");

void getStr0881(const void *table, const void *key, CHBString *out) __asm__("FUN_0807c09c");
void *find0881(const char *name) __asm__("FUN_0913df64");
void act0881(void *p) __asm__("FUN_0913e144");
void actB0881(void *p, CHBString *s) __asm__("FUN_0913e3d8");
void actC0881(void *p, CHBString *s) __asm__("FUN_0913e16c");

void actD0881(void *p, int v) __asm__("FUN_0913e444");
void getInt0881(const void *table, const void *key, int *out) __asm__("FUN_0807c07c");

int f0881ec04() __asm__("FUN_0881ec04");
int f0881ece0() __asm__("FUN_0881ece0");
int f0881ee84() __asm__("FUN_0881ee84");

int f0881edc4() __asm__("FUN_0881edc4");

int f0881edc4()
{
    CHBTrace trace(&trace0881edc4);
    CHBString name;
    getStr0881(tbl0881edc4, key0881edc4, &name);
    if (trace.isEnabled(64))
        trace.debug(msgA0881edc4, name.c_str());
    void *p = find0881(name.c_str());
    if (!p) {
        trace.error(msgB0881edc4);
        return 0;
    }
    act0881(p);
    return 0;
}

int f0881ece0()
{
    CHBTrace trace(&trace0881edc4);
    CHBString a;
    CHBString b;
    getStr0881(tbl0881ece0, keyA0881ece0, &a);
    getStr0881(tbl0881ece0, keyB0881ece0, &b);
    if (trace.isEnabled(64))
        trace.debug(msg0881ece0, a.c_str(), b.c_str());
    void *p = find0881(a.c_str());
    if (!p) {
        trace.error(msgB0881edc4);
        return 0;
    }
    actB0881(p, &b);
    return 0;
}

int f0881ee84()
{
    CHBTrace trace(&trace0881edc4);
    CHBString a;
    CHBString b;
    getStr0881(tbl0881ee84, keyA0881ee84, &a);
    getStr0881(tbl0881ee84, keyB0881ee84, &b);
    if (trace.isEnabled(64))
        trace.debug(msg0881ee84, a.c_str(), b.c_str());
    void *p = find0881(a.c_str());
    if (!p) {
        trace.error(msgB0881edc4);
        return 0;
    }
    actC0881(p, &b);
    return 0;
}

int f0881ec04()
{
    CHBTrace trace(&trace0881edc4);
    CHBString name;
    int value = 0;
    getStr0881(tbl0881ec04, keyA0881ec04, &name);
    getInt0881(tbl0881ec04, keyB0881ec04, &value);
    if (trace.isEnabled(64))
        trace.debug(msg0881ec04, name.c_str(), value);
    void *p = find0881(name.c_str());
    if (!p) {
        trace.error(msgB0881edc4);
        return 0;
    }
    actD0881(p, value);
    return 0;
}
