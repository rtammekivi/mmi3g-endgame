/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN7CHBListI11CGLayerInfoE6resizeEiRKS0_=0x080b151c _ZN7CHBListI11CGLayerInfoEixEi=0x080b034c memcpy=0x08049910 _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 */
#include "CGAtlasController.h"

extern const CGnTraceContext traceGetLayers __asm__("d_0980ba28");

template <> void CHBList<CGLayerInfo>::resize(int n, const CGLayerInfo &fill);
template <> CGLayerInfo &CHBList<CGLayerInfo>::operator[](int i);

enum { SceneryLayers = 8, ImageLayers = 9, SurfaceLayers = 10, SoarTerrainLayers = 11 };
enum { LevelAmount = 32, SceneryLods = 36 };

class CAtlasSurfaceModule {
public:
    unsigned char getFirstLevel() const { return m_firstLevel; }

private:
    int m_0[10];
    unsigned char m_firstLevel;
};

class CAtlasSoarTerrainModule {
public:
    CGBoundingBox getBounding() const { return (const CGBoundingBox &)m_area; }
    SGArea getArea() const { return m_area; }
    float getResolution() const { return m_resolution; }
    int getDepth() const { return m_depth; }
    int getTileSize() const { return m_tileSize; }
    unsigned char getLevel() const { return m_level; }

private:
    int m_0[9];
    unsigned char m_level;
    float m_resolution;
    int m_depth;
    int m_48[2];
    SGArea m_area;
    int m_tileSize;
};

inline const CAtlasSurfaceModule *getSurface(const CHeapObject *module)
{
    return (const CAtlasSurfaceModule *)(const void *)module;
}

inline const CAtlasSoarTerrainModule *getSoarTerrain(const CHeapObject *module)
{
    return (const CAtlasSoarTerrainModule *)(const void *)module;
}

inline unsigned makeAtlasLayerHandle(unsigned type, unsigned char database, unsigned char level)
{
    return type << 24 | database << 16 | level;
}

void CGAtlasController::getLayers(unsigned type, CHBList<CGLayerInfo> &layers)
{
    CGnTraceScope trace(&traceGetLayers);
    unsigned char i;
    lockMutex(&m_mutex);
    for (i = 0; i < MaximumDatabaseAmount; i++) {
        if (m_databases[i].m_state == SGAtlasDatabase::Ready) {
            if (m_databases[i].m_soarTerrain.m_object) {
                if (type == SoarTerrainLayers) {
                    int count = layers.count();
                    layers.resize(count + 1, CGLayerInfo());
                    CGLayerInfo &layer = layers[count];
                    layer.m_type = CGLayerInfo::SoarTerrain;
                    layer.m_handle = makeAtlasLayerHandle(SoarTerrainLayers, i, 0);
                    layer.m_soarTerrain.m_bounding = getSoarTerrain(m_databases[i].m_soarTerrain.m_object)->getBounding();
                    *(SGPoint *)layer.m_soarTerrain.m_10 = getSoarTerrain(m_databases[i].m_soarTerrain.m_object)->getArea().m_from;
                    *(double *)layer.m_soarTerrain.m_18 = getSoarTerrain(m_databases[i].m_soarTerrain.m_object)->getResolution();
                    layer.m_soarTerrain.m_depth = getSoarTerrain(m_databases[i].m_soarTerrain.m_object)->getDepth();
                    layer.m_soarTerrain.m_24[0] = getSoarTerrain(m_databases[i].m_soarTerrain.m_object)->getTileSize();
                    layer.m_soarTerrain.m_24[1] = getSoarTerrain(m_databases[i].m_soarTerrain.m_object)->getLevel();
                    layer.m_soarTerrain.m_24[2] = 1;
                }
            } else if (m_databases[i].m_surface.m_object) {
                if (type == SurfaceLayers) {
                    for (unsigned char level = getSurface(m_databases[i].m_surface.m_object)->getFirstLevel(); level < LevelAmount; level++) {
                        int count = layers.count();
                        layers.resize(count + 1, CGLayerInfo());
                        CGLayerInfo &layer = layers[count];
                        layer.m_type = CGLayerInfo::Surface;
                        layer.m_handle = makeAtlasLayerHandle(SurfaceLayers, i, level);
                        unsigned char &layerLevel = layer.m_surface.m_level;
                        layerLevel = level;
                        ((SGArea &)layer.m_surface.m_bounding).m_from.set(-1800000000, -1800000000);
                        ((SGArea &)layer.m_surface.m_bounding).m_to.set(-1800000000, -1800000000);
                    }
                }
            } else if (type == SceneryLayers) {
                int count = layers.count();
                layers.resize(count + 1, CGLayerInfo());
                CGLayerInfo &layer = layers[count];
                layer.m_type = CGLayerInfo::Scenery;
                layer.m_handle = makeAtlasLayerHandle(SceneryLayers, i, 0);
                layer.m_scenery.m_bounding.m_left = -1800000000;
                layer.m_scenery.m_bounding.m_top = -900000000;
                layer.m_scenery.m_bounding.m_right = 1800000000;
                layer.m_scenery.m_bounding.m_bottom = 900000000;
                layer.m_scenery.m_lods = SceneryLods;
            } else if (type == ImageLayers) {
                int count = layers.count();
                layers.resize(count + 1, CGLayerInfo());
                CGLayerInfo &layer = layers[count];
                layer.m_type = CGLayerInfo::Image;
                layer.m_handle = makeAtlasLayerHandle(ImageLayers, i, 0);
            }
        }
    }
    unlockMutex(&m_mutex);
    m_changed = 0;
}
