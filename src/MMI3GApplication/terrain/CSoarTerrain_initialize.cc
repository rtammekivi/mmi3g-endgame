/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/terrain */
#include "CSoarTerrain.h"

Bool CSoarTerrain::initialize()
{
    CGnTraceNull trace;
    GN_DISABLED_TRACE(0);
    m_sampleAmount = SampleAmount;
    return true;
}
