/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN18CLwtPoiGeoSearcherD0Ev=0x08f27f8c _ZN18CLwtPoiGeoSearcherD1Ev=0x08f27f44 _ZThn72_N18CLwtPoiGeoSearcherD0Ev=0x08f27f80 _ZThn72_N18CLwtPoiGeoSearcherD1Ev=0x08f27f38 _ZTV18CLwtPoiGeoSearcher=0x09922d64 _ZN15CLwtPoiSearcherD2Ev=0x08f284cc _ZN21CLwtPoiLocationTargetD2Ev=0x0822c488 _ZdlPv=0x0807e414 */
#include "CLwtPoiSearch.h"

CLwtPoiGeoSearcher::~CLwtPoiGeoSearcher()
{
    m_iterator = 0;
}
