/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdaPv=0x0806a4d4 _ZN9X0806d398D1Ev=0x0806d398 _ZN9T0806d3ecD1Ev=0x0806d3ec */
struct X0806d398 {
    ~X0806d398();
    char m_d[12];
};

struct T0806d3ec {
    ~T0806d3ec();
    int m_0;
    int m_4;
    X0806d398 *m_items;
    X0806d398 m_last;
};

T0806d3ec::~T0806d3ec()
{
    delete[] m_items;
    m_items = 0;
}
