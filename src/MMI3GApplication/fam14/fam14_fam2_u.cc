/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN7CHBListI9E08112630EC1ERKS1_=0x08112630 _Z10hbListCopyI9E08112630EvPT_PKS1_i=0x081124e8 _ZN9E08112630C1Ev=0x08d65c98 _ZN9E08112630C1ERKS_=0x08d65cd0 _ZN7CHBListI9E08123e00EC1ERKS1_=0x08123e00 _Z10hbListCopyI9E08123e00EvPT_PKS1_i=0x08123d84 _ZN9E08123e00C1Ev=0x08d316c8 _ZN9E08123e00C1ERKS_=0x08123d00 _ZN7CHBListI9E081c4d50EC1ERKS1_=0x081c4d50 _Z10hbListCopyI9E081c4d50EvPT_PKS1_i=0x081c440c _ZN9E081c4d50C1Ev=0x081c40d8 _ZN9E081c4d50C1ERKS_=0x081c4d34 _ZN7CHBListI9E08319550EC1ERKS1_=0x08319550 _Z10hbListCopyI9E08319550EvPT_PKS1_i=0x083194d4 _ZN9E08319550C1Ev=0x08319350 _ZN9E08319550C1ERKS_=0x0831936c _ZN7CHBListI9E0833ee00EC1ERKS1_=0x0833ee00 _Z10hbListCopyI9E0833ee00EvPT_PKS1_i=0x0813cf24 _ZN9E0833ee00C1Ev=0x0833f6c0 _ZN9E0833ee00C1ERKS_=0x0833f684 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#include "CHBList.h"
struct E08112630 {
    E08112630();
    E08112630(const E08112630 &o);
    ~E08112630();
    char m_d[68];
};
template CHBList<E08112630>::CHBList(const CHBList &other);

#include "CHBList.h"
struct E08123e00 {
    E08123e00();
    E08123e00(const E08123e00 &o);
    ~E08123e00();
    char m_d[40];
};
template CHBList<E08123e00>::CHBList(const CHBList &other);

#include "CHBList.h"
struct E081c4d50 {
    E081c4d50();
    E081c4d50(const E081c4d50 &o);
    ~E081c4d50();
    char m_d[24];
};
template CHBList<E081c4d50>::CHBList(const CHBList &other);

#include "CHBList.h"
struct E08319550 {
    E08319550();
    E08319550(const E08319550 &o);
    ~E08319550();
    char m_d[12];
};
template CHBList<E08319550>::CHBList(const CHBList &other);

#include "CHBList.h"
struct E0833ee00 {
    E0833ee00();
    E0833ee00(const E0833ee00 &o);
    ~E0833ee00();
    char m_d[116];
};
template CHBList<E0833ee00>::CHBList(const CHBList &other);
