/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0842c118 __asm__("d_09cdbef0");
extern const char fmt1_0842c118[] __asm__("s_095126e0");
extern const char fmt2_0842c118[] __asm__("s_0951273c");
extern const char fmt3_0842c118[] __asm__("s_09512778");
extern const char fmt4_0842c118[] __asm__("s_095127b8");
extern const char fmt5_0842c118[] __asm__("s_095127f8");
const char *name1_0842c118(const int *) __asm__("FUN_084297dc");
const char *name2_0842c118(const int *) __asm__("FUN_08429668");
int chk_0842c118(char *, int) __asm__("FUN_08430da8");
char *find_0842c118(char *, char *) __asm__("FUN_08429ee4");
void mk_0842c118(char *, char *, char *) __asm__("FUN_084366bc");
void add_0842c118(char *, char *) __asm__("FUN_0842c0fc");
void rm_0842c118(char *) __asm__("FUN_08436824");
int do_0842c118(char *, char *, char *, int *, char *, int, int) __asm__("FUN_08435b44");
void fin_0842c118(char *) __asm__("FUN_0842a274");
typedef void (*Fn0842c118)(char *, char *, char *, int *);

void f0842c118(char *self, char *p, char *q, int *c, char *const x, const int y) __asm__("FUN_0842c118");
void f0842c118(char *self, char *p, char *q, int *c, char *const x, const int y)
{
    CHBTrace t(&ti0842c118);
    t.info(fmt1_0842c118, (unsigned char)*p, (unsigned char)*q, name1_0842c118(c), (unsigned char)*x, y);
    if (*p && *q) {
        if (y && *c != 3 && !chk_0842c118(self + 84, 0)) {
            char *m = *(char **)(self + 16);
            char *vt = *(char **)m;
            int code = 10;
            (*(Fn0842c118 *)(vt + 124 + 4))(m, p, q, &code);
        } else {
            char *o = find_0842c118(self, q);
            if (!o) {
                char l[28];
                mk_0842c118(l, q, self + 84);
                t.info(fmt2_0842c118, (unsigned char)*p, (unsigned char)*q);
                add_0842c118(self + 28, l);
                o = find_0842c118(self, q);
                rm_0842c118(l);
            }
            if (o) {
                int r = do_0842c118(o, p, q, c, x, y, 1);
                if (!r) {
                    t.info(fmt3_0842c118, (unsigned char)*p, (unsigned char)*q);
                } else {
                    t.error(fmt4_0842c118, name2_0842c118(&r));
                }
                char *m = *(char **)(self + 16);
                char *vt = *(char **)m;
                (*(Fn0842c118 *)(vt + 124 + 4))(m, p, q, &r);
            }
            fin_0842c118(self);
        }
    } else {
        t.error(fmt5_0842c118);
        char *m = *(char **)(self + 16);
        char *vt = *(char **)m;
        int code = 4;
        (*(Fn0842c118 *)(vt + 124 + 4))(m, p, q, &code);
    }
}
