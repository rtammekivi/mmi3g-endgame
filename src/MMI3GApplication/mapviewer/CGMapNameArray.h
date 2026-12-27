#ifndef CGMAPNAMEARRAY_H
#define CGMAPNAMEARRAY_H

#pragma interface
#include "CGMapName.h"

struct SGMapNameLineSource;

class CGMapNameArray {
public:
    CGMapNameArray();
    CGMapName *first() const { return m_first; }
    CGMapName *last() const { return m_last; }
    int count() const { return m_count; }
    unsigned shownCount() const { return m_shownCount; }
    void clear() __asm__("FUN_092a1bea");
    void setSorted(int isSorted) __asm__("FUN_092a1b88");
    int append(CGMapName *name) __asm__("FUN_092a1c26");
    int contains(const CGMapName *name) const __asm__("FUN_092a1ccc");
    int remove(CGMapName *name) __asm__("FUN_092a1d00");
    CGMapName *find(const SGMapNameLineSource &source) __asm__("FUN_092a1d54");
    CGMapName *find(unsigned id) __asm__("FUN_092a1f3c");
    void beginUpdate() __asm__("FUN_092a1bc4");
    void addCollisions(CGMapCollision *collision) __asm__("FUN_092a1d88");
    void releaseImages(CGMapNameContext *view, CGMapNameDrawContext *context, const SGMapNamePoint &offset, void *target, CGMapCollision *collision, int mode) __asm__("FUN_092a1db8");
    void releaseHidden(CGMapNameDrawContext *context, CGMapCollision *collision) __asm__("FUN_092a1ea0");

private:
    friend class CGMapNameManager;

    CGMapName *m_first;
    CGMapName *m_last;
    int m_count;
    int m_shownCount;
    int m_type;
    int m_isSorted;
};

#endif
