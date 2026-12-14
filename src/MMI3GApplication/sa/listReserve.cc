/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI9R09067650EvPT_PKS1_i=0x08566658 _ZN7CHBListI9R09067650E7reserveEi=0x09067650 _ZN9R09067738C1Ev=0x0855e086 _Z10hbListCopyI9R09067738EvPT_PKS1_i=0x0855e8ec _ZN7CHBListI9R09067738E7reserveEi=0x09067738 _ZN9R0917c908C1Ev=0x0917c6d4 _ZN9D080728e0D1Ev=0x080728e0 _Z10hbListCopyI9R0917c908EvPT_PKS1_i=0x088e5350 _ZN7CHBListI9R0917c908E7reserveEi=0x0917c908 _ZN9R09077f70C1Ev=0x08590264 _ZN9D08077774D1Ev=0x08077774 _Z10hbListCopyI9R09077f70EvPT_PKS1_i=0x08590800 _ZN7CHBListI9R09077f70E7reserveEi=0x09077f70 _ZN9R0906c454C1Ev=0x085ad8d8 _Z10hbListCopyI9R0906c454EvPT_PKS1_i=0x085af138 _ZN7CHBListI9R0906c454E7reserveEi=0x0906c454 */
#include "CHBList.h"

struct R09067650 {
    char m_d[8];
};
template void CHBList<R09067650>::reserve(int n);

struct R09067738 {
    R09067738();
    char m_d[24];
};
template void CHBList<R09067738>::reserve(int n);

struct D080728e0 {
    ~D080728e0();
    char m_d[16];
};
struct R0917c908 {
    R0917c908();
    int m_0;
    D080728e0 m_4;
};
template void CHBList<R0917c908>::reserve(int n);

struct D08077774 {
    ~D08077774();
    char m_d[4];
};
struct R09077f70 {
    R09077f70();
    int m_0;
    D08077774 m_4;
};
template void CHBList<R09077f70>::reserve(int n);

struct R0906c454 {
    R0906c454();
    virtual ~R0906c454();
    char m_d[180];
};
template void CHBList<R0906c454>::reserve(int n);
