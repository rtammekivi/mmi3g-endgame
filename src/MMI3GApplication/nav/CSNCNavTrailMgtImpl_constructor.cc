/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CSNCNavTrailMgtImplC1Ev=0x081f4a54 _ZTV19CSNCNavTrailMgtImpl=0x094167a8 _ZN18CNavTrailMgtObjectC2Ev=0x08075388 _ZN19CSNCNavTrailMgtStubC2Ev=0x08e570a8 _ZN19CNavTrailRingReaderC2Ev=0x08e45ecc _ZN15CNavOrderVectorC1Ei=0x08e469f4 _ZN19CNavTrailMgtFromGRMC1EP19CSNCNavTrailMgtImpl=0x081f54c0 */
#include "CSNCNavTrailMgtImpl.h"

enum { MAX_ORDERS = 8 };

CSNCNavTrailMgtImpl::CSNCNavTrailMgtImpl()
    : m_auftragVector(MAX_ORDERS), m_channel(trailRingSpeicher.openServiceChannel()), m_fromGRM(this)
{
    readNext(0);
}
