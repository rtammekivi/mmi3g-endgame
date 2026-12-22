/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN19CGNavMetaDataStreamC1Ev=0x0807dd08 _ZN19CGNavMetaDataStreamD1Ev=0x0807d524 _ZN13CGNavMetaDataC1ERKjRK19CGNavMetaDataStream=0x08152f3c _ZN13CGNavMetaDataD1Ev=0x08152f58 _ZN7CHBListI18CGNavMetaDataEntryED1Ev=0x08152e78 _ZN18CGNavMetaDataEntryC1Ev=0x08151aa8 */
#include "CGNavRouteMemoryImpl.h"
#include "CHBList.h"

template CHBList<CGNavMetaDataEntry>::~CHBList();

int CGNavMetaDataMap::find(const unsigned &key) const
{
    return findEntry(CGNavMetaData(key, CGNavMetaDataStream()));
}
