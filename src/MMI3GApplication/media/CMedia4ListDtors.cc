/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI9R0839b224ED1Ev=0x0839b224 _ZN7CHBListI9R087af6acED1Ev=0x087af6ac _ZN7CHBListI9R087cf6a0ED1Ev=0x087cf6a0 */
#include "CHBList.h"
#include "CHBString.h"

struct R0839b224 {
    int m_a;
    CHBString m_s;
    char m_pad[8];
};

struct R087af6ac {
    char m_pad[12];
    CHBString m_s;
};

struct R087cf6a0 {
    char m_pad[16];
    CHBString m_s;
};

template CHBList<R0839b224>::~CHBList();
template CHBList<R087af6ac>::~CHBList();
template CHBList<R087cf6a0>::~CHBList();
