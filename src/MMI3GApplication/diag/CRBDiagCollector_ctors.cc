/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN7CHBListIhEC1Ei=0x08386b84 _ZN7CHBListIhEixEi=0x0835cd80 _ZN7CHBListIiEC1Ei=0x0806b5d4 _ZN16CRBDiagCollectorC1EP19CRBDiagBlockFactoryPKcS3_=0x093ab630 _ZN16CRBDiagCollectorC1EP19CRBDiagBlockFactoryPKcS3_S3_=0x093ab5a0 _ZTV16CRBDiagCollector=0x09a24f58 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CRBDiagCollector.h"

extern const char textCollector[] __asm__("s_09a25008");

CRBDiagCollector::CRBDiagCollector(CRBDiagBlockFactory *factory, const char *text, const char *name, const char *processor)
    : CRBDiagBlock(name, 7, processor)
    , m_40(0)
    , m_44(0)
    , m_text(text)
    , m_factory(factory)
    , m_values(0)
    , m_count(0)
    , m_64(0)
    , m_68(0)
    , m_72(0)
    , m_isSorted(0)
    , m_80(0)
    , m_places(3)
    , m_kinds(3)
    , m_received(3)
    , m_required(3)
{
}

CRBDiagCollector::CRBDiagCollector(CRBDiagBlockFactory *factory, const char *name, const char *processor)
    : CRBDiagBlock(name ? name : textCollector, 7, processor)
    , m_40(0)
    , m_44(0)
    , m_factory(factory)
    , m_values(0)
    , m_count(0)
    , m_64(0)
    , m_68(0)
    , m_72(0)
    , m_isSorted(1)
    , m_80(0)
    , m_places(3)
    , m_kinds(3)
    , m_received(3)
    , m_required(3)
{
}
