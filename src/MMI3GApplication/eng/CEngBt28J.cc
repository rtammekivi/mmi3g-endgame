/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int step08900e1c(char *) __asm__("FUN_0890097c");
int look08900e1c(const char *, int *) __asm__("FUN_0804c55c");
void octor08900e1c(int *, char *) __asm__("FUN_08902134");
void oset08900e1c(int *, const char *) __asm__("FUN_089026dc");
int ev08900e1c(const char *) __asm__("FUN_085d0c80");
void odtor08900e1c(int *) __asm__("FUN_08902188");
int close08900e1c(int) __asm__("FUN_0804930c");
void fail08900e1c(int, const char *, const char *) __asm__("FUN_0807eea8");
void reset08900e1c(char *) __asm__("FUN_08900b0c");
int open08900e1c(const char *, int *) __asm__("FUN_0804961c");

extern const CHBTraceInfo i08900e1c __asm__("d_09d032a8");
extern const char w1_08900e1c[] __asm__("s_096bb714");
extern const char wa_08900e1c[] __asm__("s_096bb704");
extern const char wb_08900e1c[] __asm__("s_096bb70c");
extern const char k_08900e1c[] __asm__("s_096bb73c");
extern const char f_08900e1c[] __asm__("s_096ba378");
extern const char fm_08900e1c[] __asm__("s_096bb758");
extern const char o_08900e1c[] __asm__("s_096ba3d8");
extern const char e_08900e1c[] __asm__("s_096bb768");

int f08900e1c(char *self, int mode) __asm__("FUN_08900e1c");
int f08900e1c(char *self, int mode)
{
    CHBTrace t(&i08900e1c);
    struct {
        int e;
        int pad[17];
        int ob;
    } L;
    t.warning(w1_08900e1c, mode ? wa_08900e1c : wb_08900e1c);
    char *s1 = *(char **)(self + 20) + 108;
    __asm__("" : "+r"(s1));
    if (!*(int *)s1) {
        if (!mode) {
            step08900e1c(self);
            if (!look08900e1c(k_08900e1c, &L.e)) {
                octor08900e1c(&L.ob, self);
                oset08900e1c(&L.ob, k_08900e1c);
                ev08900e1c(k_08900e1c);
                odtor08900e1c(&L.ob);
            }
        }
        int h;
        int p = *(int *)(self + 24);
        if (!p || (h = close08900e1c(p)) != 0) {
            fail08900e1c(812, f_08900e1c, fm_08900e1c);
        } else {
            *(int *)(self + 24) = h;
            reset08900e1c(self);
            if (mode == 1 && open08900e1c(o_08900e1c, (int *)(self + 24))) {
                close08900e1c(*(int *)(self + 24));
                *(int *)(self + 24) = h;
                t.error(e_08900e1c);
            }
        }
    }
    return 0;
}
