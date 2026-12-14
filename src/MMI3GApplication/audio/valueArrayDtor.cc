/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN11CValueEntryD1Ev=0x0890e270 _ZN13CValueEntry15D1Ev=0x09079524 */

struct CValueEntry {
    ~CValueEntry();
    char m_0[20];
};

struct CValueEntry15 {
    ~CValueEntry15();
    CValueEntry m_0[15];
};

CValueEntry15::~CValueEntry15()
{
}
