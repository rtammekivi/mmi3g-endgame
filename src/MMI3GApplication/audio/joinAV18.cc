/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const char first0907a428[] __asm__("s_0998de58");
extern const char sep0907a428[] __asm__("s_0998de5c");

struct E0907a428 {
    int m_0;
};
struct L0907a428 {
    int m_count;
    E0907a428 *at(int i) __asm__("FUN_0883c050");
};
CHBString &fmt0907a428(E0907a428 *e, CHBString &s) __asm__("FUN_0907a350");

CHBString *join0907a428(L0907a428 *l, CHBString *out) __asm__("FUN_0907a428");
CHBString *join0907a428(L0907a428 *l, CHBString *out)
{
    *out = first0907a428;
    CHBString tmp;
    for (int i = 0; i < l->m_count;) {
        if (i != 0)
            *out += sep0907a428;
        E0907a428 *e = l->at(i++);
        *out += fmt0907a428(e, tmp);
    }
    return out;
}

extern const char first0907a4b8[] __asm__("s_0998de58");
extern const char sep0907a4b8[] __asm__("s_0998de5c");

struct E0907a4b8 {
    int m_0;
};
struct L0907a4b8 {
    int m_count;
    E0907a4b8 *at(int i) __asm__("FUN_0883bc3c");
};
CHBString &fmt0907a4b8(E0907a4b8 *e, CHBString &s) __asm__("FUN_0907a318");

CHBString *join0907a4b8(L0907a4b8 *l, CHBString *out) __asm__("FUN_0907a4b8");
CHBString *join0907a4b8(L0907a4b8 *l, CHBString *out)
{
    *out = first0907a4b8;
    CHBString tmp;
    for (int i = 0; i < l->m_count;) {
        if (i != 0)
            *out += sep0907a4b8;
        E0907a4b8 *e = l->at(i++);
        *out += fmt0907a4b8(e, tmp);
    }
    return out;
}
