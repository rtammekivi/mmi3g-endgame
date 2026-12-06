/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN10CTripleSubC1Ev=0x08f7bf24 _ZN7CTripleC1Ev=0x084a7bf0 */
struct CTripleSub {
    CTripleSub();
    int m_0[3];
};

struct CTriple {
    CTriple();
    int m_0;
    int m_4;
    int m_8;
    CTripleSub m_c;
};

CTriple::CTriple() : m_0(0), m_4(0), m_8(0)
{
}
