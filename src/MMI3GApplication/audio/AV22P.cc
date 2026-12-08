/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t09078cbc __asm__("d_09d7e340");
extern const char path09078cbc[] __asm__("s_0998d9bc");
extern const char fmt09078cbc[] __asm__("s_0998d9c4");
int stat09078cbc(const char *path, char *st) __asm__("FUN_0804c55c");
int f09078cbc() __asm__("FUN_09078cbc");
int f09078cbc()
{
    CHBTrace trace(&t09078cbc);
    struct {
        int a;
        int b;
        int size;
        char rest[60];
    } st;
    if (!stat09078cbc(path09078cbc, (char *)&st)) {
        trace.info(fmt09078cbc, st.size / 1024);
        return st.size;
    }
    return 0;
}
