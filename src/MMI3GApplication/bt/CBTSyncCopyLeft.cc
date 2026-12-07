/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CHBTrace.h"
#include "CHBString.h"

struct Sub0897aa84 {
    int copy(Sub0897aa84 *dst, const CHBString &s) __asm__("FUN_08737d6c");
};
extern const CHBTraceInfo trace0897aa84 __asm__("d_09d05fdc");
extern const char msg0897aa84[] __asm__("s_096f3434");
class C0897aa84 {
public:
    void on(const CHBString &s) __asm__("FUN_0897aa84");
    char m_0[0xd8];
    char m_d8[0x24];
    char m_fc[0x108 - 0xfc];
};
struct Hold0897aa84 {
    char m_0[0xfc];
    Sub0897aa84 *m_fc;
    char m_100[8];
    CHBString m_108;
};
void C0897aa84::on(const CHBString &s)
{
    Hold0897aa84 *h = (Hold0897aa84 *)this;
    CHBTrace trace(&trace0897aa84);
    if (trace.isEnabled(64))
        trace.debug(msg0897aa84, s.c_str());
    h->m_108 = s;
    h->m_fc->copy((Sub0897aa84 *)((char *)this + 0xd8), s);
}

struct Sub0897a96c {
    int copy(char *dst, char *src) __asm__("FUN_08737d6c");
};
extern const CHBTraceInfo trace0897a96c __asm__("d_09d06024");
extern const char msg0897a96c[] __asm__("s_096f33b4");
int check0897a96c(char *a, char *b) __asm__("FUN_080949b0");
struct Arg0897a96c {
    char m_0[20];
    char *m_14;
};
void f0897a96c(char *self, Arg0897a96c *arg) __asm__("FUN_0897a96c");
void f0897a96c(char *self, Arg0897a96c *arg)
{
    CHBTrace trace(&trace0897a96c);
    if (check0897a96c(arg->m_14, self + 0x114)) {
        trace.info(msg0897a96c);
        Sub0897a96c *p = *(Sub0897a96c **)(self + 0xfc);
        p->copy(self + 0xd8, self + 0xd8 + 48);
    }
}
