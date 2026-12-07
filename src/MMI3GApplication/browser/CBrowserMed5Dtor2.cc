/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN8BDBaseD2D2Ev=0x08c78280 _ZN7BDImplDD1Ev=0x083a8384 _ZN7BDImplDD0Ev=0x083a8280 _ZTV7BDImplD=0x094eb554 _ZN3BDAD1Ev=0x083ac7a4 _ZN3BDBD1Ev=0x083a12b4 _ZN3BDCD1Ev=0x083aced4 _ZN3BDDD1Ev=0x083a8218 _ZN3BDED1Ev=0x083acc70 _ZN3BDFD1Ev=0x0839e224 _ZN3BDGD1Ev=0x0839ef38 */
#pragma interface
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileD[] __asm__("s_094eb5a0");

struct BDBaseD2 {
    virtual ~BDBaseD2();
    int m_4[10];
};
struct BDA { ~BDA(); int m_[1]; };
struct BDB { ~BDB(); int m_[1]; };
struct BDC { ~BDC(); int m_[1]; };
struct BDD { ~BDD(); int m_[1]; };
struct BDE { ~BDE(); int m_[1]; };
struct BDF { ~BDF(); int m_[1]; };
struct BDG { ~BDG(); int m_[1]; };

struct BDTarget {
    virtual ~BDTarget();
};

void releaseA(void *p, int a) __asm__("FUN_083ac2c4");
void releaseB(void *p, int a) __asm__("FUN_083aec7c");

struct BDImplD : public BDBaseD2 {
    ~BDImplD();
    CHBString m_44;
    BDG m_48;
    BDF m_52;
    BDE m_56;
    int m_60[1];
    int m_64[10];
    void *m_104;
    int m_108[5];
    BDTarget *m_128;
    int m_132[1];
    BDD m_136;
    int m_140[20];
    BDC m_220;
    int m_224[21];
    BDB m_308;
    int m_312[9];
    CHBString m_348;
    BDA m_352;
};

BDImplD::~BDImplD()
{
    if (m_104 == 0)
        hbAssertFailed(96, fileD);
    if (m_104) {
        releaseA(m_104, 0);
        releaseB(this, 0);
    }
    if (m_128) {
        delete m_128;
        m_128 = 0;
    }
}
