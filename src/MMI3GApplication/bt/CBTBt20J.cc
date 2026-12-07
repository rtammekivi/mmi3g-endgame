/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct ListJ {
    int m_count;
};

class CBrowserJ {
public:
    int find089893f0(ListJ *list, char *key) __asm__("FUN_089893f0");
    void post08989314(ListJ *list) __asm__("FUN_08989314");
    void f08989f1c(ListJ *list, char *key) __asm__("FUN_08989f1c");
};

void move089890a8(ListJ *list, int from, int to) __asm__("FUN_089890a8");
void insert08989db0(ListJ *list, int at, int n, char *key) __asm__("FUN_08989db0");

extern const CHBTraceInfo trace08989f1c __asm__("d_09d06abc");

void CBrowserJ::f08989f1c(ListJ *list, char *key)
{
    CHBTrace trace(&trace08989f1c);
    int i = find089893f0(list, key + 4);
    if (i != -1)
        move089890a8(list, i, i);
    if (list->m_count > 19)
        move089890a8(list, 19, list->m_count - 1);
    insert08989db0(list, 0, 1, key);
    post08989314(list);
}
