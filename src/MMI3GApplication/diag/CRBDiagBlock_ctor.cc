/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringaSEPKc=0x0806a1b8 _ZN12CRBDiagBlockC1EPKciS1_=0x093a6430 _ZN14CRBDiagOutputsC1Ev=0x093a6418 _ZTV12CRBDiagBlock=0x09a24940 */
#include "CRBDiagBlock.h"

CRBDiagBlock::CRBDiagBlock(const char *name, int kind, const char *processor)
    : m_name(name)
{
    if (processor)
        m_processor = processor;
}
