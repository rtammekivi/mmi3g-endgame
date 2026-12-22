/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CSNCWPNavigationImplC1Ev=0x081f6ae4 _ZTV20CSNCWPNavigationImpl=0x09417158 _ZN19CWPNavigationObjectC2Ev=0x08075388 _ZN20CSNCWPNavigationStubC2Ev=0x08e5799c _ZN14CNavRingReaderC2Ev=0x08e45ecc _ZN15CNavOrderVectorC1Ei=0x08e469f4 _ZN20CWPNavigationFromMMIC1EP20CSNCWPNavigationImpl=0x081f878c _ZN21CWPNavigationFromRGWPC1EP20CSNCWPNavigationImpl=0x081f7e0c */
#include "CSNCWPNavigationImpl.h"

enum { MAX_ORDERS = 8 };

CSNCWPNavigationImpl::CSNCWPNavigationImpl()
    : m_auftragVector(MAX_ORDERS), m_channel(ringSpeicher.openServiceChannel()), m_fromMMI(this), m_fromRGWP(this)
{
    readNext(0);
}
