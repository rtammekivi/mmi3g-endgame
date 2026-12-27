/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/terrain */
/* asmtree-syms: strncpy=0x0804b1ac _ZN18CSoarTerrainHeaderC1Ev=0x08cf0340 */
#include "CSoarTerrain.h"

extern "C" char *strncpy(char *target, const char *source, unsigned size);

extern const char soarTerrainMagic[] __asm__("s_0982b6f0");

CSoarTerrainHeader::CSoarTerrainHeader()
{
    m_size = 0;
    m_version.m_major = 0;
    m_24 = 0;
    m_20 = 0;
    m_version.m_minor = 0;
    strncpy(m_magic, soarTerrainMagic, sizeof(m_magic) - 1);
    m_dataOffset = 0;
    m_28 = 0;
    m_range.m_minY = 0;
    m_range.m_maxY = 0;
    m_range.m_minX = 0;
    m_range.m_maxX = 0;
    m_resolution = 0.0;
    m_range.m_levelCount = 2;
    m_exponent = 0;
    m_height = 0;
    m_width = 0;
}
