/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9R08674794C1EPKc=0x08609af8 _ZN9R086747fcC1EPKc=0x08609af8 _ZN9R08674864C1EPKc=0x08609af8 _ZN9R086748ccC1EPKc=0x08609af8 _ZN9R08674b94C1EPKc=0x08609af8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct R08674794 {
    R08674794(const char *);
    ~R08674794();
    int m_;
};
extern const CHBTraceInfo ti08674794 __asm__("d_09ce3efc");
extern const char info08674794[] __asm__("d_09ce3c30");
extern const char str08674794[] __asm__("s_095b7784");
R08674794 f08674794() __asm__("FUN_08674794");
R08674794 f08674794()
{
    CHBTrace t(&ti08674794);
    G g(info08674794);
    return R08674794(str08674794);
}

struct R086747fc {
    R086747fc(const char *);
    ~R086747fc();
    int m_;
};
extern const CHBTraceInfo ti086747fc __asm__("d_09ce3ef0");
extern const char info086747fc[] __asm__("d_09ce3c30");
extern const char str086747fc[] __asm__("s_095b77b0");
R086747fc f086747fc() __asm__("FUN_086747fc");
R086747fc f086747fc()
{
    CHBTrace t(&ti086747fc);
    G g(info086747fc);
    return R086747fc(str086747fc);
}

struct R08674864 {
    R08674864(const char *);
    ~R08674864();
    int m_;
};
extern const CHBTraceInfo ti08674864 __asm__("d_09ce3cc8");
extern const char info08674864[] __asm__("d_09ce3c30");
extern const char str08674864[] __asm__("s_095b77dc");
R08674864 f08674864() __asm__("FUN_08674864");
R08674864 f08674864()
{
    CHBTrace t(&ti08674864);
    G g(info08674864);
    return R08674864(str08674864);
}

struct R086748cc {
    R086748cc(const char *);
    ~R086748cc();
    int m_;
};
extern const CHBTraceInfo ti086748cc __asm__("d_09ce3ee4");
extern const char info086748cc[] __asm__("d_09ce3c30");
extern const char str086748cc[] __asm__("s_095b7804");
R086748cc f086748cc() __asm__("FUN_086748cc");
R086748cc f086748cc()
{
    CHBTrace t(&ti086748cc);
    G g(info086748cc);
    return R086748cc(str086748cc);
}

struct R08674b94 {
    R08674b94(const char *);
    ~R08674b94();
    int m_;
};
extern const CHBTraceInfo ti08674b94 __asm__("d_09ce3f08");
extern const char info08674b94[] __asm__("d_09ce3c30");
extern const char str08674b94[] __asm__("s_095b7834");
R08674b94 f08674b94() __asm__("FUN_08674b94");
R08674b94 f08674b94()
{
    CHBTrace t(&ti08674b94);
    G g(info08674b94);
    return R08674b94(str08674b94);
}
