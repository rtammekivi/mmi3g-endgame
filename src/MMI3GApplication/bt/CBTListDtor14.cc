/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN9E08985768D1Ev=0x08985740 _ZN7CHBListI9E08985768ED1Ev=0x08985768 _ZN9E08980edcD1Ev=0x08980ecc _ZN7CHBListI9E08980edcED1Ev=0x08980edc _ZN9E0881fa74D1Ev=0x0881f990 _ZN7CHBListI9E0881fa74ED1Ev=0x0881fa74 _ZN9E08989028C1Ev=0x0898887a _ZN7CHBListI9E08989028EC1Ei=0x08989028 _Znaj=0x0807e760 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E08985768 {
    ~E08985768();
    int m[6];
};

template CHBList<E08985768>::~CHBList();

struct E08980edc {
    ~E08980edc();
    int m[2];
};

template CHBList<E08980edc>::~CHBList();

struct E0881fa74 {
    ~E0881fa74();
    int m[2];
};

template CHBList<E0881fa74>::~CHBList();

struct E08989028 {
    int m[2];
    E08989028();
};
template <> CHBList<E08989028>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08989028[m_capacity])), m_default()
{
}
