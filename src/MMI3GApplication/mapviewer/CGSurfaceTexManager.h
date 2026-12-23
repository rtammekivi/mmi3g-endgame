#ifndef CGSURFACETEXMANAGER_H
#define CGSURFACETEXMANAGER_H

#pragma interface

#include "CGGMemTracker.h"
#include "CGSurfaceData.h"
#include "CHBSortedList.h"

typedef CHBList<CGSurfaceArea> CGSurfaceAreaList;
template <> CGSurfaceAreaList::CHBList();
template <> CGSurfaceAreaList::~CHBList();

typedef CHBMapEntry<unsigned char, CGSurfaceAreaList> CGSurfaceAreaEntry;
template <> CGSurfaceAreaEntry::CHBMapEntry();
template <> CGSurfaceAreaEntry::~CHBMapEntry();
template <> CGSurfaceAreaEntry::CHBMapEntry(const unsigned char &key, const CGSurfaceAreaList &value);

typedef CHBList<CGSurfaceAreaEntry> CGSurfaceAreaEntryList;
template <> const CGSurfaceAreaEntry &CGSurfaceAreaEntryList::operator[](int index) const;
template <> void CGSurfaceAreaEntryList::resize(int count, const CGSurfaceAreaEntry &value);

typedef CHBSortedList<CGSurfaceAreaEntry, CHBCompareEntries<CGSurfaceAreaEntry, CHBCompareKeys<unsigned char> > >
    CGSurfaceSortedAreas;
template <> int CGSurfaceSortedAreas::find(const CGSurfaceAreaEntry &value) const;

struct CGSurfaceAreaMap : CGSurfaceSortedAreas {
    ~CGSurfaceAreaMap();
    int insertEntry(const CGSurfaceAreaEntry &entry) __asm__("FUN_09360df4");
    int findKey(const unsigned char &key) const { return find(CGSurfaceAreaEntry(key, CGSurfaceAreaList())); }
    void add(const unsigned char &key, const CGSurfaceAreaList &value) { insertEntry(CGSurfaceAreaEntry(key, value)); }
    CGSurfaceAreaList &value(int index) { return const_cast<CGSurfaceAreaEntry &>(at(index)).m_value; }
};

class CGSurfaceTextureJob;
template <> void CHBList<CGSurfaceTextureJob *>::insert(int index, int n, CGSurfaceTextureJob *const *values);

struct CGSurfaceTextureJobList : CHBList<CGSurfaceTextureJob *> {
    void append(CGSurfaceTextureJob *const &job) { insert(count(), 1, &job); }
};

class CGSurfaceTexManager {
public:
    virtual ~CGSurfaceTexManager();
    void updateTextures() __asm__("FUN_093601b0");
    void getTextures(const CGSurfaceArea &area, unsigned level, CGSurfaceTextureJobList &jobs) __asm__("FUN_093607dc");
    const CGSurfaceAreaMap &getUpdatedAreas() __asm__("FUN_09360e7c");

private:
    void freeTexture(CGSurfaceTexture *texture) __asm__("FUN_0935fe78");
    int freeLeastRecentlyUsedTex() __asm__("FUN_0935feec");
    void createTexture(CGSurfaceTexture *texture) __asm__("FUN_0935ffb0");

    unsigned m_memoryLimit;
    CGSurfaceTextureContainer *m_textures;
    CHBMutex m_mutex;
    CGSurfaceAreaMap m_updatedAreas;
};

#endif
