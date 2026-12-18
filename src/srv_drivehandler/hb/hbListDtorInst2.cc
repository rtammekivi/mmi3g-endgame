/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN9E08043becD1Ev=0x08043bb6 _ZN7CHBListI9E08043becED1Ev=0x08043bec _ZN9E08043ebcD1Ev=0x08043eac _ZN7CHBListI9E08043ebcED1Ev=0x08043ebc _ZN9E08043f54D1Ev=0x08043f44 _ZN7CHBListI9E08043f54ED1Ev=0x08043f54 _ZN9E080539b8D1Ev=0x08053962 _ZN7CHBListI9E080539b8ED1Ev=0x080539b8 _ZN9E0806a7e8D1Ev=0x0806a782 _ZN7CHBListI9E0806a7e8ED1Ev=0x0806a7e8 _ZdaPv=0x08055104 _ZN7CHBListI9D08049ed8ED1Ev=0x08049ed8 _ZN7CHBListI9D0804b1b0ED1Ev=0x0804b1b0 _ZN7CHBListI9D08071554ED1Ev=0x08071554 */
#include "CHBList.h"

struct E08043bec {
    ~E08043bec();
    int m_d[2];
};
template CHBList<E08043bec>::~CHBList();

struct E08043ebc {
    ~E08043ebc();
    int m_d[2];
};
template CHBList<E08043ebc>::~CHBList();

struct E08043f54 {
    ~E08043f54();
    int m_d[2];
};
template CHBList<E08043f54>::~CHBList();

struct E080539b8 {
    ~E080539b8();
    int m_d[2];
};
template CHBList<E080539b8>::~CHBList();

struct E0806a7e8 {
    ~E0806a7e8();
    int m_d[2];
};
template CHBList<E0806a7e8>::~CHBList();

struct D08049ed8 { ~D08049ed8() {} int m_d[3]; };
template CHBList<D08049ed8>::~CHBList();

struct D0804b1b0 { ~D0804b1b0() {} int m_d[3]; };
template CHBList<D0804b1b0>::~CHBList();

struct D08071554 { ~D08071554() {} int m_d[4]; };
template CHBList<D08071554>::~CHBList();
