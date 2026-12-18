/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace089007d4 __asm__("d_09d032d8");
extern const char path1_089007d4[] __asm__("s_096ba3f0");
extern const char path2_089007d4[] __asm__("s_096bb1a0");
extern const char name_089007d4[] __asm__("s_096ba3d8");
extern const char m1_089007d4[] __asm__("s_096bb158");
extern const char m2_089007d4[] __asm__("s_096bb1c4");
extern const char m3_089007d4[] __asm__("s_096bb214");
extern const char m4_089007d4[] __asm__("s_096bb248");
extern const char m5_089007d4[] __asm__("s_096bb294");

struct sqlite3;
extern "C" {
int open089007d4(const char *name, sqlite3 **db) __asm__("FUN_0804961c");
int close089007d4(sqlite3 *db) __asm__("FUN_0804930c");
}

struct S089007d4 {
    char pad[24];
    sqlite3 *m_24;
    bool exists(const char *path) __asm__("FUN_088ff97c");
    void use(const char *path) __asm__("FUN_088ff818");
    bool create() __asm__("FUN_089006e4");
    bool open() __asm__("FUN_089007d4");
};

bool S089007d4::open()
{
    CHBTrace trace(&trace089007d4);
    int fresh = exists(path1_089007d4);
    fresh ^= 1;
    if (!fresh) {
        use(path1_089007d4);
    } else {
        trace.warning(m1_089007d4, path2_089007d4);
        fresh = exists(path2_089007d4);
        fresh ^= 1;
        if (!fresh)
            use(path2_089007d4);
        else
            trace.warning(m2_089007d4, path2_089007d4);
    }
    if (open089007d4(name_089007d4, &m_24)) {
        close089007d4(m_24);
        m_24 = 0;
        trace.error(m3_089007d4);
        return false;
    }
    if (fresh) {
        if (!create()) {
            trace.error(m4_089007d4);
            return false;
        }
        trace.warning(m5_089007d4);
    }
    return true;
}
