#ifndef CG2DOVERLAY_H
#define CG2DOVERLAY_H

#pragma interface

#include "CGGlobeRenderer.h"
#include "CGGRImageInstance.h"
#include "CHBSortedList.h"

class CGGRTransform;

class CG2DOverlayImage {
public:
    CG2DOverlayImage(CGImage *image, const CScreenRect &area, const SGGlobePoint &origin, const CGSurfaceColor &color);

private:
    int m_0[8];
};

class CG2DOverlay {
public:
    CG2DOverlay(const SGGlobePosition &position);
    ~CG2DOverlay();
    void add(CG2DOverlayImage *image) __asm__("FUN_09321c28");
    void addShadow(CG2DOverlayImage *image) __asm__("FUN_09321c54");

    int draw(const CGGRTransform &transform, CGAGLQnx *graphics, CGSurfaceQnx *surface) const __asm__("FUN_0932198c");

private:
    int m_0[13];
};

template <> CG2DOverlay *&CHBList<CG2DOverlay *>::operator[](int index);
template <> void CHBList<CG2DOverlay *>::resize(int count, CG2DOverlay *const &fill);
template <> CHBList<CG2DOverlay *>::~CHBList();

class CG2DOverlayList : public CHBList<CG2DOverlay *> {
public:
    CG2DOverlayList(int count);
    ~CG2DOverlayList();
    int insertSorted(CG2DOverlay *const &overlay) __asm__("FUN_0930b7ec");
    int find(CG2DOverlay *const &overlay) const __asm__("FUN_0930a134");
    void remove(int first, int last) __asm__("FUN_0930a198");

private:
    int m_16[2];
};

typedef CHBList<CGGRImageInstanceGroup *> CG2DGroupList;

template <> CG2DGroupList::CHBList();
template <> CG2DGroupList::~CHBList();
template <> CGGRImageInstanceGroup *&CG2DGroupList::operator[](int index);
template <> void CG2DGroupList::resize(int count, CGGRImageInstanceGroup *const &fill);
template <> void CG2DGroupList::insert(int index, int count, CGGRImageInstanceGroup *const *values);
void removeGroups(CG2DGroupList *groups, int first, int last) __asm__("FUN_09309884");
int findGroup(const CG2DGroupList *groups, CGGRImageInstanceGroup *const &group) __asm__("FUN_09307344");

typedef CHBMapEntry<int, CG2DGroupList> CG2DGroupEntry;

template <> CG2DGroupEntry::CHBMapEntry(const int &kind, const CG2DGroupList &groups);
template <> CG2DGroupEntry::~CHBMapEntry();

class CG2DGroupMap {
public:
    CG2DGroupMap();
    ~CG2DGroupMap();
    int count() const { return m_count; }
    CG2DGroupEntry &operator[](int index) __asm__("FUN_0930868c");
    int find(const CG2DGroupEntry &entry) const __asm__("FUN_0930ba84");
    int insertSorted(const CG2DGroupEntry &entry) __asm__("FUN_0930be2c");
    int find(const int &kind) const { return find(CG2DGroupEntry(kind, CG2DGroupList())); }

private:
    int m_count;
    int m_4[9];
};

#endif
