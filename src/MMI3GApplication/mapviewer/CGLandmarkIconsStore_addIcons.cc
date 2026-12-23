/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 _ZN16SGLandmarkBoundsC1Ev=0x080bbd60 _ZN16SGLandmarkBoundsC1ERK15SGLandmarkPointRK14SGLandmarkSize=0x080bc2a0 _ZN18CGLandmarkAreaListC1Ev=0x092a4a6c _ZN18CGLandmarkAreaListD1Ev=0x092a4a84 _ZN11CHBMapEntryI17SGLandmarkIconKeyiEC1ERKS0_RKi=0x092a3aa0 _ZN11CHBMapEntryI17SGLandmarkIconKeyiED1Ev=0x092a3ac8 _ZN11CHBMapEntryI14SGLandmarkTile16SGLandmarkBoundsEC1ERKS0_RKS1_=0x092a3ad8 _ZN11CHBMapEntryI14SGLandmarkTile16SGLandmarkBoundsED1Ev=0x092a3af8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBTrace.h"
#include "CGLandmarkIconsStore.h"

extern const CHBTraceInfo traceLandmarkAdd __asm__("d_09d88f34");
extern const char textTile[] __asm__("s_09a015e0");
extern const char textBuilding[] __asm__("s_09a015f8");
extern const char textImage[] __asm__("s_09a01610");
extern const char textDuplicate[] __asm__("s_09a01624");

struct SGLandmarkBuilding {
    unsigned long long m_id;
    unsigned char m_details;
};

struct SGLandmarkReference {
    unsigned m_level;
    unsigned long long m_id;
    unsigned m_index;
};

struct SGLandmarkPosition {
    int m_x;
    int m_y;
    int m_height;
};

struct SGLandmarkInstance {
    int m_0;
    int m_4;
};

class CGLandmarkIterator {
public:
    virtual void iterator0();
    virtual void iterator1();
    virtual void release();
    virtual void position(SGLandmarkPosition &position);
    virtual void iterator4();
    virtual int nextInstance(SGLandmarkInstance &instance);
    virtual void iterator6();
    virtual void iterator7();
    virtual void iterator8();
    virtual void iterator9();
    virtual int nextReference(SGLandmarkReference &reference);
};

class CGLandmarkBuildingSource {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual unsigned buildingCount();
    virtual void building(unsigned index, SGLandmarkBuilding &building);
    virtual unsigned partCount(unsigned building);
    virtual void slot18();
    virtual int openPart(unsigned building, unsigned part, int details, CGLandmarkIterator **iterator);
};

class CGLandmarkAreaList : public CHBSortedList<CGLandmarkBoundsEntry, CGLandmarkBoundsCompare> {
public:
    CGLandmarkAreaList();
    ~CGLandmarkAreaList();
};

int roundToInteger(double value) __asm__("FUN_09259a98");
void postLandmarkBounds(const SGLandmarkIconInfo &info) __asm__("FUN_092a557c");

template <> CHBMapEntry<SGLandmarkIconKey, int>::CHBMapEntry(const SGLandmarkIconKey &key, const int &value);
template <> CHBMapEntry<SGLandmarkTile, SGLandmarkBounds>::CHBMapEntry(const SGLandmarkTile &key, const SGLandmarkBounds &value);
template <> SGLandmarkImage &CHBList<SGLandmarkImage>::operator[](int index) __asm__("FUN_092a36cc");
template <> const CGLandmarkBoundsEntry &CHBList<CGLandmarkBoundsEntry>::operator[](int index) const __asm__("FUN_092a45cc");
template <> int CHBSortedList<CGLandmarkIconEntry, CGLandmarkIconCompare>::insertSorted(const CGLandmarkIconEntry &value) __asm__("FUN_092a5020");
template <> int CHBSortedList<CGLandmarkBoundsEntry, CGLandmarkBoundsCompare>::find(const CGLandmarkBoundsEntry &value) const __asm__("FUN_092a5174");
template <> int CHBSortedList<CGLandmarkBoundsEntry, CGLandmarkBoundsCompare>::insertSorted(const CGLandmarkBoundsEntry &value) __asm__("FUN_092a542c");

void CGLandmarkIconsStore::addIcons(const CGLandmarkBuildingPointer &tile)
{
    CHBTrace trace(&traceLandmarkAdd);
    CGLandmarkAreaList areas;
    CGLandmarkBuildingSource *source = tile->m_source;
    if (!source) {
        hbAssertFailed(274, iconsStoreFile);
    } else {
        const SGLandmarkTile &id = tile->m_tile;
        trace.info(textTile, id.m_level, id.m_id);
        unsigned buildings = source->buildingCount();
        for (unsigned building = 0; building < buildings; building++) {
            SGLandmarkBuilding info;
            source->building(building, info);
            if (info.m_details & 9) {
                trace.info(textBuilding, info.m_id, info.m_details);
                unsigned parts = source->partCount(building);
                for (unsigned part = 0; part < parts; part++) {
                    CGLandmarkIterator *iterator;
                    if (!source->openPart(building, part, 3, &iterator)) {
                        hbAssertFailed(295, iconsStoreFile);
                    } else {
                        SGLandmarkPosition position;
                        iterator->position(position);
                        SGLandmarkBounds area(SGLandmarkPoint(position.m_x, position.m_y), SGLandmarkSize(1, 1));
                        SGLandmarkInstance instance;
                        while (iterator->nextInstance(instance)) {
                            SGLandmarkReference reference;
                            while (iterator->nextReference(reference)) {
                                SGLandmarkIconKey key(tile->m_tile, SGLandmarkTile(reference.m_level, reference.m_id), reference.m_index);
                                int id = allocateImage();
                                trace.info(textImage, key.m_image.m_level, key.m_image.m_id, key.m_size);
                                int isAdded = m_icons.insertSorted(CGLandmarkIconEntry(key, id));
                                if (isAdded) {
                                    SGLandmarkImage &image = m_images[id - 1];
                                    image.m_0 = roundToInteger(position.m_x * 0.0072);
                                    image.m_4 = roundToInteger(position.m_y / 90.0);
                                    int index = areas.find(CGLandmarkBoundsEntry(key.m_image, SGLandmarkBounds()));
                                    if (index < 0)
                                        areas.insertSorted(CGLandmarkBoundsEntry(key.m_image, area));
                                    else
                                        const_cast<SGLandmarkBounds &>(areas.at(index).m_value).unite(area);
                                } else {
                                    trace.warning(textDuplicate, key.m_image.m_level, key.m_image.m_id, key.m_size);
                                    releaseImage(id);
                                }
                            }
                        }
                        iterator->release();
                    }
                }
            }
        }
    }
    for (int i = 0; i < areas.count(); i++) {
        SGLandmarkIconInfo info;
        info.m_tile = areas.at(i).m_key;
        info.m_image = tile->m_tile;
        info.m_bounds = areas.at(i).m_value;
        postLandmarkBounds(info);
    }
}
