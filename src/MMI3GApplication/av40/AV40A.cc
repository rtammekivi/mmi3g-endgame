/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo ti086076ec __asm__("d_09ce305c");
extern const char err086076ec[] __asm__("s_095a47c0");
extern const char dbg086076ec[] __asm__("s_095a47fc");
extern const char inf086076ec[] __asm__("s_095a4834");
CHBString *at086076ec(void *list, int i) __asm__("FUN_0806c590");
void lock086076ec(char *) __asm__("FUN_0807a1cc");
void f086076ec(char *self, void *list, const int &msg) __asm__("FUN_086076ec");

void f086076ec(char *self, void *list, const int &msg)
{
    CHBString x;
    CHBTrace trace(&ti086076ec);
    if (msg != 2) {
        trace.error(err086076ec, (int)msg);
    } else {
        int i = 0;
        do {
            x = *at086076ec(list, i);
            if (trace.isEnabled(64))
                trace.debug(dbg086076ec, x.c_str(), i);
            int k = 10 - i;
            if (k == 1) {
                char *m = self + 0x17c;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 2) {
                char *m = self + 0x194;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 3) {
                char *m = self + 0x1ac;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 4) {
                char *m = self + 0x1c4;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 5) {
                char *m = self + 0x1dc;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 6) {
                char *m = self + 0x1f4;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 7) {
                char *m = self + 0x20c;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 8) {
                char *m = self + 0x224;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 9) {
                char *m = self + 0x23c;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 10) {
                char *m = self + 0x254;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            } else
                trace.info(inf086076ec, 10);
            i++;
        } while (i <= 9);
    }
}
