/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace89717cc __asm__("d_09d05e50");
extern const char m89717cc[] __asm__("s_096f0c04");
char *find08970328(char *self) __asm__("FUN_08970328");
int *keys08968066(void *m) __asm__("FUN_08968066");
int *keyAt0896dfc0(int *l, int i) __asm__("FUN_0896dfc0");
int *vals0896807a(void *m) __asm__("FUN_0896807a");
int *valAt08073230(int *l, int i) __asm__("FUN_08073230");
char *sink08968046(void *m) __asm__("FUN_08968046");
void *cur08968034(void *m) __asm__("FUN_08968034");
void fail08976c64(void *o, int c) __asm__("FUN_08976c64");

void look089717cc(char *self) __asm__("FUN_089717cc");
void look089717cc(char *self)
{
    CHBTrace t(&trace89717cc);
    char *obj = find08970328(self);
    if (obj) {
        int i = 0;
        int v = 0;
        int key = *(int *)(obj + 24);
        for (; v == 0 && i < *keys08968066(*(void **)(self + 8)); i++) {
            if (*keyAt0896dfc0(keys08968066(*(void **)(self + 8)), i) == key)
                v = *valAt08073230(vals0896807a(*(void **)(self + 8)), i);
        }
        if (v == 0) {
            t.error(m89717cc);
            fail08976c64(cur08968034(*(void **)(self + 8)), 5);
        } else {
            *(int *)(obj + 44) = v;
            char *s = sink08968046(*(void **)(self + 8));
            ((int (*)(char *, char *, char *))*(int *)(*(char **)s + 8))(s, obj + 44, obj + 28);
        }
    }
}

extern const CHBTraceInfo trace89716dc __asm__("d_09d05dfc");
char *find089703c0(char *self) __asm__("FUN_089703c0");

void look089716dc(char *self) __asm__("FUN_089716dc");
void look089716dc(char *self)
{
    CHBTrace t(&trace89716dc);
    char *obj = find089703c0(self);
    if (obj) {
        int i = 0;
        int v = 0;
        int key = *(int *)(obj + 24);
        for (; v == 0 && i < *keys08968066(*(void **)(self + 8)); i++) {
            if (*keyAt0896dfc0(keys08968066(*(void **)(self + 8)), i) == key)
                v = *valAt08073230(vals0896807a(*(void **)(self + 8)), i);
        }
        if (v == 0 && *(int *)(obj + 48)) {
            t.error(m89717cc);
            fail08976c64(cur08968034(*(void **)(self + 8)), 5);
        } else {
            *(int *)(obj + 44) = v;
            char *s = sink08968046(*(void **)(self + 8));
            ((int (*)(char *, char *, char *))*(int *)(*(char **)s + 8))(s, obj + 44, obj + 28);
        }
    }
}
