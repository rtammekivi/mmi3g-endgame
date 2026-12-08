/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9R087151f4C1Ev=0x0856a2ac _ZN10R087151f4SD1Ev=0x08563ce8 _Z10hbListCopyI9R087151f4EvPT_PKS1_i=0x0856bb54 _ZN7CHBListI9R087151f4E7reserveEi=0x087151f4 _ZN9R08715d80C1Ev=0x08570000 _ZN10R08715d80SD1Ev=0x08077774 _Z10hbListCopyI9R08715d80EvPT_PKS1_i=0x08578370 _ZN7CHBListI9R08715d80E7reserveEi=0x08715d80 _ZN9R08715ec4C1Ev=0x08591b10 _ZN10R08715ec4SD1Ev=0x08077774 _Z10hbListCopyI9R08715ec4EvPT_PKS1_i=0x08591fe4 _ZN7CHBListI9R08715ec4E7reserveEi=0x08715ec4 _ZN9R0871614cC1Ev=0x08574618 _ZN10R0871614cSD1Ev=0x08569c90 _Z10hbListCopyI9R0871614cEvPT_PKS1_i=0x08578f44 _ZN7CHBListI9R0871614cE7reserveEi=0x0871614c _ZN9R08716290C1Ev=0x08590700 _ZN10R08716290SD1Ev=0x085906a8 _Z10hbListCopyI9R08716290EvPT_PKS1_i=0x08590b00 _ZN7CHBListI9R08716290E7reserveEi=0x08716290 _ZN9R08734ec0C1Ev=0x0907bef4 _ZN10R08734ec0SD1Ev=0x08077774 _Z10hbListCopyI9R08734ec0EvPT_PKS1_i=0x08733358 _ZN7CHBListI9R08734ec0E7reserveEi=0x08734ec0 _ZN9R08735e00C1Ev=0x0907bd8c _ZN10R08735e00SD1Ev=0x08077774 _Z10hbListCopyI9R08735e00EvPT_PKS1_i=0x08732af8 _ZN7CHBListI9R08735e00E7reserveEi=0x08735e00 _ZN9R08735f44C1Ev=0x0907c05c _ZN10R08735f44SD1Ev=0x08077774 _Z10hbListCopyI9R08735f44EvPT_PKS1_i=0x08732c8c _ZN7CHBListI9R08735f44E7reserveEi=0x08735f44 */
#include "CHBList.h"

struct R087151f4S {
    ~R087151f4S();
    char m_d[28];
};
struct R087151f4 {
    R087151f4();
    char m_p[44];
    R087151f4S m_s;
};
template void CHBList<R087151f4>::reserve(int n);

struct R08715d80S {
    ~R08715d80S();
    char m_d[8];
};
struct R08715d80 {
    R08715d80();
    char m_p[12];
    R08715d80S m_s;
};
template void CHBList<R08715d80>::reserve(int n);

struct R08715ec4S {
    ~R08715ec4S();
    char m_d[4];
};
struct R08715ec4 {
    R08715ec4();
    char m_p[4];
    R08715ec4S m_s;
};
template void CHBList<R08715ec4>::reserve(int n);

struct R0871614cS {
    ~R0871614cS();
    char m_d[116];
};
struct R0871614c {
    R0871614c();
    char m_p[8];
    R0871614cS m_s;
};
template void CHBList<R0871614c>::reserve(int n);

struct R08716290S {
    ~R08716290S();
    char m_d[20];
};
struct R08716290 {
    R08716290();
    char m_p[4];
    R08716290S m_s;
};
template void CHBList<R08716290>::reserve(int n);

struct R08734ec0S {
    ~R08734ec0S();
    char m_d[8];
};
struct R08734ec0 {
    R08734ec0();
    char m_p[8];
    R08734ec0S m_s;
};
template void CHBList<R08734ec0>::reserve(int n);

struct R08735e00S {
    ~R08735e00S();
    char m_d[8];
};
struct R08735e00 {
    R08735e00();
    char m_p[8];
    R08735e00S m_s;
};
template void CHBList<R08735e00>::reserve(int n);

struct R08735f44S {
    ~R08735f44S();
    char m_d[8];
};
struct R08735f44 {
    R08735f44();
    char m_p[8];
    R08735f44S m_s;
};
template void CHBList<R08735f44>::reserve(int n);
