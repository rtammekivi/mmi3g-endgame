/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11ExtMed7RingC1Ei=0x083ace90 _ZN11ExtMed7RingD1Ev=0x083aced4 _ZN11ExtMed7RingD0Ev=0x083aceec _ZTV11ExtMed7Ring=0x094ec9f4 _Znaj=0x0807e760 memset=0x0804b7cc */
#pragma interface

extern "C" void *memset(void *, int, unsigned);

class ExtMed7Ring {
public:
    ExtMed7Ring(int n);
    virtual ~ExtMed7Ring();

private:
    unsigned long long *m_4;
    int m_8;
    int m_12;
    int m_16;
};

ExtMed7Ring::ExtMed7Ring(int n)
{
    m_12 = 0;
    m_16 = 0;
    m_8 = n;
    m_4 = new unsigned long long[n];
    memset(m_4, 0, m_8 * 8);
}
