/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"
extern const CHBTraceInfo trace08771f78 __asm__("d_09cf7900");
extern const char enter08771f78[] __asm__("s_095e76ac");
extern const char sql08771f78[] __asm__("s_095e76cc");
extern const long long id08771f78 __asm__("d_095e76e0");
extern const CHBTraceInfo trace087722bc __asm__("d_09cf7918");
extern const char enter087722bc[] __asm__("s_095e77f0");
extern const char sql087722bc[] __asm__("s_095e7810");
extern const long long id087722bc __asm__("d_095e7820");
struct Query {
    int select(long long id, int c, const int d, const CHBString &sql, int p0, int p1, int p2, int p3, const void *key, int p5) __asm__("FUN_08771e3c");
};
struct C {
    void fa() __asm__("FUN_08771f78");
    void fb() __asm__("FUN_087722bc");
    char pad0[0x1ac];
    Query m_query;
};
void C::fa() {
    CHBTrace trace(&trace08771f78);
    trace.info(enter08771f78);
    m_query.select(id08771f78, -1, -1, CHBString(sql08771f78), 0, -1, 0, 0, 0, -1);
}
void C::fb() {
    CHBTrace trace(&trace087722bc);
    trace.info(enter087722bc);
    m_query.select(id087722bc, -1, -1, CHBString(sql087722bc), 0, -1, 0, 0, 0, -1);
}
