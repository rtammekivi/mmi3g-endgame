/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memcpy=0x08049910 sqrtf=0x08049788 _ZNK7CHBListI15CGSceneryBufferEixEi=0x093633ec _ZN12CGSceneryBoxC1Ev=0x093c6244 */
#include "CGCityModelRendererBase.h"

extern "C" float sqrtf(float value);
extern "C" float _FSin(float angle, int quadrant) __asm__("FUN_0804a10c");
static inline float cosine(float angle) { return _FSin(angle, 1); }

int CGCityModelRendererBase::findBuilding(unsigned long long id, CGCityBuildingSize &size)
{
    CGCityModelLock lock(&m_semaphore);
    unsigned level = 0;
    CGSceneryBox box;
    int isFound = 0;
    for (int i = 0; i < tileCount(); i++) {
        const CGSceneryTile &tile = static_cast<const CGCityModelRendererBase *>(this)->tile(i);
        for (int j = 0; j < tile.buffers().count(); j++) {
            const CGSceneryBuffer &buffer = tile.buffers()[j];
            if (id == buffer.m_id && level <= buffer.m_level) {
                level = buffer.m_level;
                box = buffer.m_box;
                isFound = 1;
            }
        }
    }
    if (isFound) {
        CGSceneryPoint extent = box.size();
        float latitude = (box.m_minimum[1] + box.m_maximum[1]) * 3.14159274f / 3600000000.0f;
        float width = extent.m_x;
        width *= cosine(latitude);
        width *= 1.1111112f;
        float height = extent.m_y * 1.1111112f;
        float area = width * width + height * height;
        size.m_radius = sqrtf(area);
        float top = extent.m_z;
        size.m_height = top;
    }
    return isFound;
}
