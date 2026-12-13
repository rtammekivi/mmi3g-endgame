/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI9E09062f48EC1ERKS1_=0x09062f48 _Z10hbListCopyI9E09062f48EvPT_PKS1_i=0x0855e308 _ZN9E09062f48C1Ev=0x0855e078 _ZN9E09062f48C1ERKS_=0x09052bc0 _ZN7CHBListI9E09063288EC1ERKS1_=0x09063288 _Z10hbListCopyI9E09063288EvPT_PKS1_i=0x0856560c _ZN9E09063288C1Ev=0x0855e2a0 _ZN9E09063288C1ERKS_=0x09063204 _ZN7CHBListI9E09063404EC1ERKS1_=0x09063404 _Z10hbListCopyI9E09063404EvPT_PKS1_i=0x0855e8ec _ZN9E09063404C1Ev=0x0855e086 _ZN9E09063404C1ERKS_=0x09061d6c */
#include "CHBList.h"

struct E09062f48 {
    E09062f48();
    E09062f48(const E09062f48 &o);
    char m_d[16];
};

template CHBList<E09062f48>::CHBList(const CHBList &other);

struct E09063288 {
    E09063288();
    E09063288(const E09063288 &o);
    ~E09063288();
    char m_d[136];
};

template CHBList<E09063288>::CHBList(const CHBList &other);

struct E09063404 {
    E09063404();
    E09063404(const E09063404 &o);
    char m_d[24];
};

template CHBList<E09063404>::CHBList(const CHBList &other);
