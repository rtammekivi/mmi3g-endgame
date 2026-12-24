/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: floorf=0x0804cde4 ceilf=0x0804c594 __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGSceneryOutlinesC1Ev=0x0936bbcc _ZN17CGSceneryOutlinesD1Ev=0x0936baf4 _ZN12CGSceneryBoxC1Ev=0x093c6244  _ZN13CGSceneryAreaC1Ev=0x080bbd60 _ZN15CGSceneryLevelsC1Ev=0x0936b000 _ZN15CGSceneryLevelsD1Ev=0x0936b1ac _ZN7CHBListIiE6insertEiiPKi=0x0936cce4 _ZN7CHBListIiEixEi=0x0936be5c _ZN7CHBListI14CGSceneryImageE6insertEiiPKS0_=0x0936ce68 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryTile.h"
#include "CGSceneryAccessor.h"
#include "CGSceneryTileLists.h"
#include "CHBTrace.h"

float roundDown(float value) __asm__("floorf");
float roundUp(float value) __asm__("ceilf");

extern const CHBTraceInfo landuseTraceInfo __asm__("d_09d8c45c");
extern const char fileName[] __asm__("s_09a1851c");
extern const char loadingLanduse[] __asm__("s_09a185fc");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern template class CHBList<int>;
extern template class CHBList<CGSceneryImage>;

struct CGSceneryLevels : CHBList<int> {
    CGSceneryLevels();
    ~CGSceneryLevels();
    void append(int level) { insert(m_count, 1, &level); }
};

void CGSceneryTile::collectLanduse(CGSceneryAccessor *const accessor, CGSceneryMaterialIndex *materials, CGSceneryMeshes *const meshes)
{
    CHBTrace trace(&landuseTraceInfo);
    unsigned amount = accessor->getLanduseCount();
    for (unsigned i = 0; i < amount; i++) {
        CGSceneryOutlines outlines;
        CGSceneryBox box;
        CGSceneryLocation location;
        CGSceneryLanduse landuse;
        accessor->getLanduse(i, landuse);
        trace.info(loadingLanduse, i, landuse.m_type, landuse.m_levels);
        CGSceneryLevels levels;
        int level = 0;
        for (unsigned bits = landuse.m_levels; bits; bits >>= 1) {
            if (bits & 1)
                levels.append(level);
            level++;
        }
        if (levels.m_count == 0)
            levels.append(0);
        for (level = 0; level < levels.m_count; level++) {
            CGSceneryShapeReader *reader;
            const int &openedLevel = levels[level];
            if (!accessor->openLanduse(i, openedLevel, &reader)) {
                hbAssertFailed(379, fileName);
            } else {
                const int &collectedLevel = levels[level];
                collectElement(i, 2, landuse.m_type, 0, collectedLevel, reader, meshes, materials, &location, &box, &outlines);
                reader->release();
            }
        }
        CGSceneryImage image;
        CScreenPoint origin((int)roundDown(box.m_minimum[0]), (int)roundDown(box.m_minimum[1]));
        CScreenSize size((int)roundUp(box.m_maximum[0]) - origin.m_x, (int)roundUp(box.m_maximum[1]) - origin.m_y);
        image.m_x = location.m_longitude;
        image.m_y = location.m_latitude;
        CScreenRect &area = reinterpret_cast<CScreenRect &>(image.m_area);
        area.m_origin = origin;
        area.m_size = size;
        area.normalize();
        m_images.append(image);
        if (box.size().length() > 0)
            m_box.add(box);
    }
}
