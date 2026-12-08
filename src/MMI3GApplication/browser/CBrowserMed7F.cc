/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo trace083aad40 __asm__("d_09cd9930");
extern const char text083aad40[] __asm__("s_094ec1ec");
extern const char textA083aad40[] __asm__("s_094ec1e0");
extern const char textB083aad40[] __asm__("s_094ec1e4");
void call083aad40(int h, const int *a, const int *b, const CHBString *c, int d, int e, int f) __asm__("FUN_08f64898");
void f083aad40(char *self, int a, int b, const CHBString *c, int d, int e) __asm__("FUN_083aad40");

void f083aad40(char *self, int a, int b, const CHBString *c, int d, int e)
{
    CHBTrace trace(&trace083aad40);
    trace.info(text083aad40, a == 1 ? textA083aad40 : textB083aad40, b, c->c_str(), d, e);
    call083aad40(*(int *)(self + 36), &a, &b, c, d, e, *(int *)(self + 20));
}
