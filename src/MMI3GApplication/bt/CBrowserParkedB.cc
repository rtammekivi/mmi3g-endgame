/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZTV7CBrwAA1=0x09656538 _ZN7CBrwAA1C1EPv=0x0881aa1c _ZN10CBase0AA1cC2Ev=0x0808581c _ZN10CBase1AA1cC2Ev=0x0881a9f8 _ZN9CHBTimerXC1EP10CBase0AA1c=0x08094968 */

struct CBase0AA1c {
    virtual ~CBase0AA1c();
    virtual void b0_0();
    virtual void b0_1();
    char pad[16 - 4];
    CBase0AA1c();
};

struct CBase1AA1c {
    virtual ~CBase1AA1c();
    char pad[16 - 4];
    CBase1AA1c();
    void fin() __asm__("FUN_0881a4a0");
};

struct CHBTimerX {
    char pad[16];
    CHBTimerX(CBase0AA1c *);
};

struct CBrwAA1 : CBase0AA1c, CBase1AA1c {
    void *m_20;
    int m_24[32];
    int m_a4;
    int m_a8;
    CHBTimerX m_ac;
    int m_bc;
    CHBTimerX m_c0;
    int m_d0;
    virtual void b0_0();
    CBrwAA1(void *p);
};

CBrwAA1::CBrwAA1(void *p)
    : CBase0AA1c(), CBase1AA1c(), m_20(p), m_a4(31), m_a8(0), m_ac(this), m_bc(1000), m_c0(this), m_d0(1000)
{
    m_24[0] = 1;
    m_24[1] = 21;
    m_24[2] = 3;
    m_24[3] = 31;
    m_24[4] = 5;
    m_24[5] = 31;
    m_24[6] = 7;
    m_24[7] = 31;
    m_24[8] = 9;
    m_24[9] = 31;
    m_24[10] = 11;
    m_24[11] = 31;
    m_24[12] = 31;
    m_24[13] = 16;
    m_24[14] = 31;
    m_24[15] = 31;
    m_24[16] = 31;
    m_24[17] = 31;
    m_24[18] = 31;
    m_24[19] = 31;
    m_24[20] = 31;
    m_24[21] = 22;
    m_24[22] = 31;
    m_24[23] = 31;
    m_24[24] = 31;
    m_24[25] = 31;
    m_24[26] = 31;
    m_24[27] = 28;
    m_24[28] = 31;
    m_24[29] = 31;
    m_24[30] = 31;
    m_24[31] = 31;
    fin();
}
