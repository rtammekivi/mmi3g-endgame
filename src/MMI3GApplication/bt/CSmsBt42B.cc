/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10StrList42BC1Ev=0x080642b0 _ZN10StrList42BD1Ev=0x0804d4b0 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo trace0897fe38 __asm__("d_09d0617c");
extern const char msgA0897fe38[] __asm__("s_096f6908");
extern const char msgB0897fe38[] __asm__("s_096f692c");
extern const char msgC0897fe38[] __asm__("s_096f694c");
extern const char msgD0897fe38[] __asm__("s_096f6974");
extern const char *const tab0897fe38[] __asm__("d_09a5044c");

struct StrList42B {
    StrList42B() __asm__("FUN_080642b0");
    ~StrList42B() __asm__("FUN_0804d4b0");
    void append(const CHBString &s) __asm__("FUN_08064d54");
    int m_[4];
};

int state42B(char *o) __asm__("FUN_089878f0");
int fwd42B(void *o, int v) __asm__("FUN_0897be0c");

void f0897fe38(char *self) __asm__("FUN_0897fe38");
void f0897fe38(char *self)
{
    CHBTrace trace(&trace0897fe38);
    StrList42B list;
    if (state42B(self + 0xd84) == 0) {
        for (int i = 0; tab0897fe38[i]; i++) {
            trace.info(msgA0897fe38, i, tab0897fe38[i]);
            CHBString s(tab0897fe38[i]);
            list.append(s);
        }
        ((void (*)(char *, StrList42B *))*(int *)(*(char **)self + 64 + 28))(self, &list);
    } else if (*(char **)(self + 0x3fc + 36) == self + 0x3fc) {
        trace.info(msgB0897fe38);
        fwd42B(*(void **)(self + 0x4e4), 0xff);
    } else if (*(char **)(self + 0x3fc + 36) == self + 0x3c0) {
        for (int i = 0; tab0897fe38[i]; i++) {
            trace.info(msgC0897fe38, i, tab0897fe38[i]);
            CHBString s(tab0897fe38[i]);
            list.append(s);
        }
        ((void (*)(char *, StrList42B *))*(int *)(*(char **)self + 64 + 28))(self, &list);
    } else {
        trace.info(msgD0897fe38);
        ((void (*)(char *, StrList42B *))*(int *)(*(char **)self + 64 + 28))(self, &list);
    }
}
