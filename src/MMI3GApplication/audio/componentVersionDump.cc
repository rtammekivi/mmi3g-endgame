/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "../hb/CHBTrace.h"
#include "../hb/CHBString.h"

extern const CHBTraceInfo traceB __asm__("d_09cd9180");
extern const char v0[] __asm__("s_09495fe4");
extern const char v1[] __asm__("s_09496020");
extern const char v2[] __asm__("s_09496034");
extern const char v3[] __asm__("s_09496048");
extern const char v4[] __asm__("s_0949605c");
extern const char v5[] __asm__("s_09496070");

const char *version1() __asm__("FUN_08376218");
const char *version2() __asm__("FUN_0837622c");
const char *version3() __asm__("FUN_08376240");
const char *version4() __asm__("FUN_08376254");
const char *version5() __asm__("FUN_08376268");

struct V0836800c;
struct O0836800c {
    V0836800c *vt;
    void dump() __asm__("FUN_0836800c");
};
struct V0836800c {
    void *m_pad[52];
    void (*setVersions)(O0836800c *, const CHBString &, const CHBString &, const CHBString &, const CHBString &, const CHBString &);
};

void O0836800c::dump()
{
    CHBTrace trace(&traceB);
    trace.info(v0);
    trace.info(v1, version1());
    trace.info(v2, version2());
    trace.info(v3, version3());
    trace.info(v4, version4());
    trace.info(v5, version5());
    vt->setVersions(this, CHBString(version1()), CHBString(version2()), CHBString(version3()), CHBString(version4()), CHBString(version5()));
}
