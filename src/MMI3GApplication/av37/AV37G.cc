/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo ti086022c8 __asm__("d_09ce2e60");
extern const char fmt1_086022c8[] __asm__("s_0959f614");
extern const char fmt2_086022c8[] __asm__("s_0959f648");
extern const char fmt3_086022c8[] __asm__("s_0959f690");
void lock086022c8(char *) __asm__("FUN_0807c6b4");
void unlock086022c8(char *) __asm__("FUN_0807c6cc");
const CHBString *at086022c8(char *, int) __asm__("FUN_080643b4");
int cmp086022c8(const char *, const char *, unsigned) __asm__("FUN_0804b0cc");
void shift086022c8(char *, int, int) __asm__("FUN_080b4860");
void put086022c8(char *, int, int, CHBString *) __asm__("FUN_08064c00");
typedef void (*Fn086022c8)(char *, char *);

int f086022c8(char *self, CHBString *key) __asm__("FUN_086022c8");
int f086022c8(char *self, CHBString *key)
{
    lock086022c8(self + 0x118);
    CHBString s;
    CHBTrace t(&ti086022c8);
    if (t.isEnabled(64))
        t.debug(fmt1_086022c8, key->c_str(), key->length());
    key->truncate(40);
    int i = 0;
    do {
        s = *at086022c8(self + 0x128, i);
        s.truncate(40);
        unsigned n = (unsigned)s.length() >= (unsigned)key->length() ? s.length() : key->length();
        if (t.isEnabled(64))
            t.debug(fmt2_086022c8, s.c_str(), n, i);
        if (!cmp086022c8(s.c_str(), key->c_str(), n))
            goto found;
        i++;
    } while (i <= 9);
    if (t.isEnabled(64))
        t.debug(fmt3_086022c8, key->c_str());
    shift086022c8(self + 0x128, 9, 9);
    put086022c8(self + 0x128, 0, 1, key);
found:
    (*(Fn086022c8 *)(*(char **)self + 28))(self, self + 0x128);
    unlock086022c8(self + 0x118);
    return 1;
}
