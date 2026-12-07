/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CSPHTelephonyClientBaseC2EPv=0x087307e0 _ZN26CSCradleDiagnoseClientBaseC2EPv=0x09199804 _ZN9CBthsSmsXC2Ei=0x089851ac _ZTV9CBthsSmsX=0x096f8bdc */
#include "CSPHTelephonyClientBase.h"
#include "CSCradleDiagnoseClientBase.h"

extern const char ctx22A[] __asm__("s_096f9a30");
extern void *gInst22A __asm__("d_09a5045c");

class CBthsSmsX : public CSPHTelephonyClientBase, public CSCradleDiagnoseClientBase {
public:
    CBthsSmsX(int a);
    virtual ~CBthsSmsX();
    int m_56;
};

CBthsSmsX::CBthsSmsX(int a)
    : CSPHTelephonyClientBase((void *)ctx22A), CSCradleDiagnoseClientBase((void *)ctx22A)
{
    m_56 = a;
    if (gInst22A == 0)
        gInst22A = this;
}
