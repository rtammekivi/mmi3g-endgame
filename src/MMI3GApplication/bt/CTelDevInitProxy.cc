/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN11CStrList215C1Ev=0x080642b0 _ZN11CStrList215D1Ev=0x0804d4b0 _ZN9CObj16215C1Ev=0x084c1f94 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_2150 __asm__("d_09cde3f8");
extern char g_09cde3dc[] __asm__("d_09cde3dc");
extern char g_09cde3cc[] __asm__("d_09cde3cc");
extern void *g_09cde408 __asm__("d_09cde408");
extern void *g_09cde404 __asm__("d_09cde404");
extern const char msg_2150_notfound[] __asm__("s_09539b3c");
extern const char msg_2150_item[] __asm__("s_09539b78");
extern const char msg_2150_created[] __asm__("s_09539b80");
extern const char msg_2150_err[] __asm__("s_09539b94");

extern "C" void F0807c09c(void *, void *, CHBString *) __asm__("FUN_0807c09c");
extern "C" void F08fb9dcc(void *) __asm__("FUN_08fb9dcc");
extern "C" int F0806d7e8(const CHBString *, const CHBString *) __asm__("FUN_0806d7e8");
extern "C" void F08fb9ea4(void *) __asm__("FUN_08fb9ea4");
extern "C" void *F08fb9e30(const char *) __asm__("FUN_08fb9e30");

struct CStrList215 {
    int m_count;
    int m_pad[3];
    CStrList215();
    ~CStrList215();
    CHBString *at(int i) __asm__("FUN_080643b4");
};

struct CObj16215 {
    int m_d[4];
    CObj16215();
};

int f084c2150() __asm__("FUN_084c2150");
int f084c2150()
{
    CHBTrace trace(&trace_2150);
    CHBString name;
    F0807c09c(g_09cde3dc, g_09cde3cc, &name);
    CStrList215 list;
    F08fb9dcc(&list);
    int i = 0;
    while (i < list.m_count) {
        if (F0806d7e8(list.at(i), &name))
            break;
        i++;
    }
    if (i == list.m_count) {
        trace.error(msg_2150_notfound, name.c_str());
        for (int j = 0; j < list.m_count; j++)
            trace.error(msg_2150_item, list.at(j)->c_str());
    } else {
        if (g_09cde408 != 0)
            F08fb9ea4(g_09cde408);
        g_09cde408 = F08fb9e30(name.c_str());
        if (g_09cde408 != 0) {
            trace.info(msg_2150_created, name.c_str());
            g_09cde404 = new CObj16215();
        } else {
            trace.error(msg_2150_err);
        }
    }
    return 0;
}
