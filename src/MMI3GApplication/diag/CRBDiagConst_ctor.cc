/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN12CRBDiagConstC1EiiPKcS1_=0x093a8f6c _ZTV12CRBDiagConst=0x09a24a50 */
#include "CRBDiagConst.h"

CRBDiagConst::CRBDiagConst(int value, int function, const char *name, const char *processor)
    : CRBDiagBlock(name, 7, processor)
    , m_value(value)
    , m_function(function)
{
}
