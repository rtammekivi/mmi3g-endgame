/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN15COrionContainerD2Ev=0x08cdf6c8 _ZN19CAtlasBaseContainerD1Ev=0x08c8c510 _ZN19CAtlasBaseContainerD0Ev=0x08c8c52c _ZTV19CAtlasBaseContainer=0x0980adf0 _ZdlPv=0x0807e414 */
#include "CAtlasSurfaceContainer.h"

CAtlasBaseContainer::~CAtlasBaseContainer()
{
    CGnTraceNull trace;
}
