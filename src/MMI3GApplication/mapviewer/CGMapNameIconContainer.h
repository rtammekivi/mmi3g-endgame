#ifndef CGMAPNAMEICONCONTAINER_H
#define CGMAPNAMEICONCONTAINER_H

#pragma interface
#include "CGMapNameIcon.h"
#include "CHBList.h"

struct SGMapNameIconEntry {
    SGMapNameIconEntry() : m_element(0), m_tile(0), m_globalLow(0), m_globalHigh(0), m_priority(0), m_style(0), m_36(0), m_40(0), m_icon(0) {}

    unsigned short m_element;
    unsigned long long m_tile;
    SGMapNamePoint m_position;
    int m_globalLow;
    int m_globalHigh;
    int m_priority;
    CGMapStylePOI *m_style;
    int m_36;
    int m_40;
    CGMapNameIcon *m_icon;
};

class CGMapNameIconContainer : public CGMapNameIcon {
public:
    virtual ~CGMapNameIconContainer();
    virtual void draw(CGMapNameDrawContext *context, int pass, int isAll, void *target) __asm__("FUN_0929bf08");
    virtual void release(CGMapNameDrawContext *context) __asm__("FUN_0929c68c");
    virtual void resetImages(CGMapNameDrawContext *context) __asm__("FUN_0929c620");
    virtual void removeFrom(CGMapCollision *collision, void *names) __asm__("FUN_0929c9b4");
    virtual void trace() __asm__("FUN_0929cab0");
    virtual void displayBounds(SGMapNamePoint *from, SGMapNamePoint *to) __asm__("FUN_0929ca20");
    virtual int isElement(unsigned long long tile, unsigned short element) __asm__("FUN_0929c878");
    virtual void drawEntries(CGMapNameDrawContext *context, int pass, int index, void *target);
    CGMapStylePOI *firstStyle() const __asm__("FUN_0929c290");
    int indexOf(int globalHigh, int globalLow) const __asm__("FUN_0929c8f0");
    int indexOf(unsigned long long tile, unsigned short element) const __asm__("FUN_0929c94c");
    void rotatedBounds(CGMapNameRect *rect, int angle) __asm__("FUN_0929cb50");
    CGMapNameIcon *createIcon(const SGMapNameIconEntry &entry) __asm__("FUN_0929bf7c");

private:
    const CHBList<SGMapNameIconEntry> &entries() const { return m_entries; }

    CHBList<SGMapNameIconEntry> m_entries;
    int m_serial;
    int m_188;
    CGMapNameContext *m_view;
};

#endif
