/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo ti08817b24 __asm__("d_09cfc2c0");
extern const char fmt1_08817b24[] __asm__("s_09654668");
extern const char fmt2_08817b24[] __asm__("s_09654678");
extern const char fmt3_08817b24[] __asm__("s_09652f04");
extern const char fmt4_08817b24[] __asm__("s_09654690");
extern const char fmt5_08817b24[] __asm__("s_096546b0");
extern const char fmt6_08817b24[] __asm__("s_096546d0");
extern const char fmt7_08817b24[] __asm__("s_096546f4");
extern CHBString ga08817b24 __asm__("d_09cfc268");
extern CHBString gb08817b24 __asm__("d_09cfc264");
const char *name08817b24(char *) __asm__("FUN_0881f348");
CHBString str08817b24(char *) __asm__("FUN_08820f80");
char *conv08817b24(const char *) __asm__("FUN_0804ba88");
int rel08817b24(char *) __asm__("FUN_0804cee0");
void fin08817b24(char *) __asm__("FUN_0881bf30");

void f08817b24(char *self, CHBString *key, int *mode) __asm__("FUN_08817b24");
void f08817b24(char *self, CHBString *key, int *mode)
{
    CHBTrace t(&ti08817b24);
    t.info(fmt1_08817b24);
    if (*mode != 2) {
        t.warning(fmt2_08817b24, *mode);
        return;
    }
    CHBString s(name08817b24(self + 0x438));
    if (t.isEnabled(64))
        t.debug(fmt3_08817b24, s.c_str());
    if (t.isEnabled(64))
        t.debug(fmt4_08817b24, key->c_str());
    if (*key != ga08817b24)
        return;
    if (s != gb08817b24)
        return;
    CHBString s2 = str08817b24(self + 0x3b4);
    char *r = conv08817b24(s2.c_str());
    if (r) {
        t.info(fmt5_08817b24);
        *(int *)(self + 0x474) = 1;
        rel08817b24(r);
    } else {
        t.info(fmt6_08817b24);
        *(char **)(self + 0x474) = r;
    }
    t.info(fmt7_08817b24);
    fin08817b24(self + 0x1c8);
}
