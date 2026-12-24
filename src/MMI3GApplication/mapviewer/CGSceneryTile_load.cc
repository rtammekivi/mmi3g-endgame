/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGSceneryOutlinesC1Ev=0x0936bbcc _ZN17CGSceneryOutlinesD1Ev=0x0936baf4 _ZN12CGSceneryBoxC1Ev=0x093c6244 _ZN19CGSceneryNamingHintC1Ev=0x093c5544 _ZN15CGSceneryLevelsC1Ev=0x0936b000 _ZN15CGSceneryLevelsD1Ev=0x0936b1ac _ZN7CHBListIiE6insertEiiPKi=0x0936cce4 _ZN7CHBListIiEixEi=0x0936be5c _ZN22CGSceneryMaterialIndexC1Ev=0x0936cc7c _ZN22CGSceneryMaterialIndexD1Ev=0x0936cc3c _ZN15CGSceneryMeshesC1Ev=0x0936d118 _ZN15CGSceneryMeshesD1Ev=0x0936d178 _ZN7CHBListI15CGSceneryBufferE7reserveEi=0x0936b330 _ZN7CHBListI17CGSceneryBuildingE7reserveEi=0x0936c908 _ZN7CHBListI15CGSceneryBufferE6insertEiiPKS0_=0x0936c0dc _ZN7CHBListI17CGSceneryBuildingE6insertEiiPKS0_=0x0936ca14 _ZN7CHBListI13CGSceneryMeshE7reserveEi=0x0936da38 _ZN7CHBListI13CGSceneryMeshE6insertEiiPKS0_=0x0936dd30 _ZN7CHBListI13CGSceneryMeshEixEi=0x0936a8ac */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryTile.h"
#include "CGSceneryAccessor.h"
#include "CGSceneryLevels.h"
#include "CHBTrace.h"

extern const CHBTraceInfo loadTraceInfo __asm__("d_09d8c468");
extern const char fileName[] __asm__("s_09a1851c");
extern const char loadingBuilding[] __asm__("s_09a18628");
extern const char initializedTile[] __asm__("s_09a18660");

void swapOutlines(CHBList<CGSceneryOutline> &to, CHBList<CGSceneryOutline> &from) __asm__("FUN_0936b400");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern template class CHBList<CGSceneryMesh>;
extern template class CHBList<CGSceneryBuffer>;
extern template class CHBList<CGSceneryBuilding>;

struct CGSceneryMaterialIndex {
    CGSceneryMaterialIndex();
    ~CGSceneryMaterialIndex();
    const CGSceneryMaterialEntry &operator[](int index) const __asm__("FUN_0936c220");
    int count() const { return m_count; }

    int m_count;
    int m_4[18];
};

void CGSceneryTile::load(CGSceneryAccessor *accessor, float height)
{
    CHBTrace trace(&loadTraceInfo);
    clear();
    CGSceneryMaterialIndex materials;
    CGSceneryMeshes meshes;
    unsigned count = accessor->getBuildingCount();
    m_buffers.reserve(count);
    for (unsigned i = 0; i < count; i++) {
        CGSceneryBuildingInfo info;
        accessor->getBuilding(i, info);
        CGSceneryOutlines outlines;
        trace.info(loadingBuilding, i, info.m_levels, info.m_id, info.m_alternateLevels);
        unsigned parts = accessor->getPartCount(i);
        m_buildings.reserve(m_buildings.m_count + parts);
        int index = m_buffers.m_count;
        CGSceneryBuffer buffer;
        reinterpret_cast<CGSceneryBuildingInfo &>(buffer) = info;
        for (unsigned part = 0; part < parts; part++) {
            m_isLoaded |= info.m_levels;
            CGSceneryLevels levels;
            int available = 0;
            for (unsigned bits = info.m_levels; bits; bits >>= 1) {
                if (bits & 1)
                    levels.append(available);
                available++;
            }
            if (levels.m_count == 0)
                levels.append(0);
            CGSceneryLocation location;
            CGSceneryBox box;
            int number = m_buildings.m_count;
            for (int level = 0; level < levels.m_count; level++) {
                CGSceneryShapeReader *reader;
                const int &openedLevel = levels[level];
                if (!accessor->openPart(i, part, openedLevel, &reader)) {
                    hbAssertFailed(206, fileName);
                } else {
                    const int &collectedLevel = levels[level];
                    collectElement(number, 0, 0, height, collectedLevel, reader, &meshes, &materials, &location, &box, &outlines);
                    reader->release();
                }
            }
            CGSceneryBuilding building;
            reinterpret_cast<CGSceneryLocation &>(building.m_object.m_0) = location;
            building.m_type = index;
            swapOutlines(building.m_outlines, outlines);
            building.m_object.m_centre = box.centre();
            building.m_object.m_scaledCentre = CGSceneryPoint();
            building.m_object.m_box = box;
            building.m_object.m_radius = 0;
            building.m_object.m_level = 0;
            building.m_object.m_elevation = 0;
            m_buildings.append(building);
            if (box.size().x() > 0)
                buffer.m_box.add(box);
        }
        m_buffers.append(buffer);
        if (buffer.m_box.size().x() > 0)
            m_box.add(buffer.m_box);
    }
    collectLanduse(accessor, &materials, &meshes);
    m_meshes.reserve(materials.count());
    for (int i = 0; i < materials.count(); i++)
        m_meshes.append(meshes[materials[i].m_value]);
    m_origin = m_box.centre();
    m_radius = 0;
    moveBuildingMeshes();
    trace.info(initializedTile, accessor, (int)m_box.minimum().x(), (int)m_box.minimum().y(), (int)m_box.maximum().x(),
               (int)m_box.maximum().y());
}
