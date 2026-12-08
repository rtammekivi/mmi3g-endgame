/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0897f84c __asm__("d_09d0614c");
extern const char msgA0897f84c[] __asm__("s_096f660c");
extern const char msgB0897f84c[] __asm__("s_096f6648");

struct Cnt42A {
    int m_count;
};

char *elem42A(void *l, int i) __asm__("FUN_0882b630");
char *key42A(void *l, int i) __asm__("FUN_0806c590");
int eq42A(void *a, void *b) __asm__("FUN_0806d7e8");
void *out42A(void *o, int j) __asm__("FUN_0883c2e0");
void *str42A(void *o) __asm__("FUN_09073158");
int assign42A(void *d, void *s) __asm__("FUN_080641d0");
void done42A(void *o) __asm__("FUN_0921c2f0");

void f0897f84c(char *self, Cnt42A *keys, void *out) __asm__("FUN_0897f84c");
void f0897f84c(char *self, Cnt42A *keys, void *out)
{
    CHBTrace trace(&trace0897f84c);
    Cnt42A *list = (Cnt42A *)(self + 0x5a4);
    if (trace.isEnabled(64))
        trace.debug(msgA0897f84c, list->m_count, keys->m_count);
    for (int i = 0; i < list->m_count; i++) {
        for (int j = 0; j < keys->m_count; j++) {
            if (*(int *)(*(char **)(elem42A(list, i) + 16) + 12) && eq42A(elem42A(list, i) + 16, key42A(keys, j)) &&
                *(int *)(elem42A(list, i) + 28) == 1) {
                assign42A(elem42A(list, i) + 12, str42A(out42A(out, j)));
                *(int *)(elem42A(list, i) + 28) = 0;
                if (trace.isEnabled(64))
                    trace.debug(msgB0897f84c, *(char **)(elem42A(list, i) + 16) + 17,
                                *(char **)(elem42A(list, i) + 12) + 17);
            }
        }
    }
    done42A(*(void **)(self + 0x5d0));
}
