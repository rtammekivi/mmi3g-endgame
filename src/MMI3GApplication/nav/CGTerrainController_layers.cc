/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN7CHBListI11CGLayerInfoEixEi=0x080b034c _ZN7CHBListI11CGLayerInfoE6resizeEiRKS0_=0x080b151c memcpy=0x08049910 */
#include "CGTerrainController.h"
#include "CGLayerInfo.h"

extern template struct CHBList<CGLayerInfo>;

extern const CGTraceInfo layerInfo __asm__("d_09813d44");

void CGTerrainController::requestGetLayerInfo(int layer, CHBList<CGLayerInfo> &layers)
{
    CGTraceScope scope(&layerInfo);
    if (layer == 12) {
        if (!m_terrain.terrain())
            return;
        int error = 0;
        int index = layers.count();
        layers.resize(index + 1, CGLayerInfo());
        CGLayerInfo &info = layers[index];
        info.m_type = CGLayerInfo::SoarTerrain;
        info.m_handle = 0x0c000000;
        info.m_soarTerrain.m_bounding.m_left = m_header.bounds().m_left;
        info.m_soarTerrain.m_bounding.m_top = m_header.bounds().m_top;
        info.m_soarTerrain.m_bounding.m_right = m_header.bounds().m_right;
        info.m_soarTerrain.m_bounding.m_bottom = m_header.bounds().m_bottom;
        info.m_soarTerrain.m_10[0] = m_header.bounds().m_left;
        info.m_soarTerrain.m_10[1] = m_header.bounds().m_top;
        reinterpret_cast<double &>(info.m_soarTerrain.m_10[2]) = m_header.scale();
        info.m_soarTerrain.m_depth = m_header.depth();
        info.m_soarTerrain.m_24[1] = m_header.version();
        info.m_soarTerrain.m_24[2] = 0;
        info.m_soarTerrain.m_24[0] = 8192;
        m_8 = error;
    }
}
