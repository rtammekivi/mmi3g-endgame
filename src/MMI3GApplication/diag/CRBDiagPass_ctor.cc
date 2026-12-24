/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CRBDiagPassC1EP19CRBDiagBlockFactoryhPKcS3_=0x093afeb8 _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN7CHBListIhEC1Ei=0x08386b84 _ZN7CHBListIhEixEi=0x0835cd80 _ZN7CHBListIsEC1Ei=0x0806b5d4 _ZN11CRBDiagPassC1EP19CRBDiagBlockFactoryPKcS3_=0x093aff24 _ZTV11CRBDiagPass=0x09a25a64 */
#include "CRBDiagPass.h"

CRBDiagPass::CRBDiagPass(CRBDiagBlockFactory *factory, const char *name, const char *processor)
    : CRBDiagBlock(name, 13, processor)
    , m_format('P')
    , m_factory(factory)
    , m_position(0)
    , m_values(0)
    , m_hasBuffer(0)
    , m_buffer(0)
    , m_groupSize(1)
    , m_received(0)
    , m_hasDenial(0)
    , m_ranges(3)
{
}

CRBDiagPass::CRBDiagPass(CRBDiagBlockFactory *factory, unsigned char format, const char *name, const char *processor)
    : CRBDiagBlock(name, 13, processor)
    , m_format(format)
    , m_factory(factory)
    , m_position(0)
    , m_values(0)
    , m_hasBuffer(0)
    , m_buffer(0)
    , m_groupSize(1)
    , m_received(0)
    , m_hasDenial(0)
    , m_ranges(3)
{
}
