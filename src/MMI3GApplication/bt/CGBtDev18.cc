/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN6TmpDevC1EiRKi=0x08f89ed8 _ZN6TmpDevD1Ev=0x08f89eee */

struct TmpDev {
    TmpDev(int b, const int &x);
    ~TmpDev();
    int m_d[2];
};

class CGBtDev18 {
public:
    int f08f8a1cc(int b) __asm__("FUN_08f8a1cc");
    int use(const TmpDev &d) __asm__("FUN_08f8a174");
};

int CGBtDev18::f08f8a1cc(int b)
{
    int x = 0;
    TmpDev d(b, x);
    return use(d);
}
