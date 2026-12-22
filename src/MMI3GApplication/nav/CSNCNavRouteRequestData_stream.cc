/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CProxyHandleC1Ev=0x08defd08 _ZN13CNavTripRouteC1Ei=0x08e31f4c _ZN21CNavSelectionCriteriaC1Ev=0x08e3a9fc _ZN16CNavValue8e3df6cC1Ev=0x08e3df6c _ZN11CHBByteListC1Ev=0x08085636 _ZN12CNavLocationC1Ev=0x081b030c _ZN16CNavValue8e3ce54C1Ev=0x08e3ce54 _ZN13CHBByteBufferC1Ev=0x0807dd08 _ZN23CSNCNavRouteRequestDataC1ER14CHBInputStream=0x081d57bc */
#include "CSNCNavRouteRequestData.h"

CSNCNavRouteRequestData::CSNCNavRouteRequestData(CHBInputStream &stream)
{
    stream >> *this;
}
