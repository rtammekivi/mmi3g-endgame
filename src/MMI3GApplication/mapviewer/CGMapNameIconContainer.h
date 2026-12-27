#ifndef CGMAPNAMEICONCONTAINER_H
#define CGMAPNAMEICONCONTAINER_H

#pragma interface
#include "CGMapNameIcon.h"
#include "CHBList.h"

struct SGMapNameIconEntry {
    SGMapNameIconEntry() : m_element(0), m_tile(0), m_globalLow(0), m_globalHigh(0), m_priority(0), m_style(0), m_offset(0, 0), m_icon(0) {}
    SGMapNameIconEntry(unsigned short element, unsigned long long tile, const SGMapNamePoint &position, int globalLow, int globalHigh, int priority,
                       CGMapStylePOI *style, const SGMapNamePoint &offset, CGMapNameIcon *icon)
        : m_element(element), m_tile(tile), m_position(&position), m_globalLow(globalLow), m_globalHigh(globalHigh), m_priority(priority), m_style(style),
          m_offset(offset), m_icon(icon)
    {
    }

    unsigned short m_element;
    unsigned long long m_tile;
    SGMapNamePoint m_position;
    int m_globalLow;
    int m_globalHigh;
    int m_priority;
    CGMapStylePOI *m_style;
    SGMapNamePoint m_offset;
    CGMapNameIcon *m_icon;
};

class CGMapNameIconContainer : public CGMapNameIcon {
public:
    CGMapNameIconContainer();
    virtual ~CGMapNameIconContainer();
    virtual void draw(CGMapNameDrawContext *context, int pass, int isAll, void *target) __asm__("FUN_0929bf08");
    virtual void release(CGMapNameDrawContext *context) __asm__("FUN_0929c68c");
    virtual void resetImages(CGMapNameDrawContext *context) __asm__("FUN_0929c620");
    virtual int collectNames(CGMapObjectSelection *hits, const SGMapNamePoint &point, CGMapNameDrawContext *context, CGMapNameIds *ids) __asm__("FUN_0929ccac");
    virtual void removeFrom(CGMapCollision *collision, void *names) __asm__("FUN_0929c9b4");
    virtual void trace() __asm__("FUN_0929cab0");
    virtual void displayBounds(SGMapNamePoint *from, SGMapNamePoint *to) __asm__("FUN_0929ca20");
    virtual int isElement(unsigned long long tile, unsigned short element) __asm__("FUN_0929c878");
    virtual void drawEntries(CGMapNameDrawContext *context, int pass, int index, void *target);
    void setStyle(CGMapStylePOI *style) __asm__("FUN_0929c0d0");
    CGMapStylePOI *firstStyle() const __asm__("FUN_0929c290");
    void addIcon(CGMapNameContext *view, CGMapNameIcon *icon, int isPlaced) __asm__("FUN_0929d1a4");
    int updatePosition(CGMapNameContext *view, int mode) __asm__("FUN_0929c064");
    int indexOf(int globalHigh, int globalLow) const __asm__("FUN_0929c8f0");
    int indexOf(unsigned long long tile, unsigned short element) const __asm__("FUN_0929c94c");
    CGMapNameIcon *iconAt(int index) __asm__("FUN_0929c24c");
    void iconPosition(int index, SGMapNamePoint &position) __asm__("FUN_0929c268");
    void rotatedBounds(CGMapNameRect *rect, int angle) __asm__("FUN_0929cb50");
    CGMapNameIcon *createIcon(const SGMapNameIconEntry &entry) __asm__("FUN_0929bf7c");
    int isOpen() const __asm__("FUN_0929bf68");
    void close() __asm__("FUN_0929bf52");
    void open() __asm__("FUN_0929bf3c");
    unsigned serial() const __asm__("FUN_0929c050");
    int iconCount() const { return m_entries.count(); }

private:
    friend class CGMapNameManager;

    const CHBList<SGMapNameIconEntry> &entries() const { return m_entries; }

    CHBList<SGMapNameIconEntry> m_entries;
    int m_serial;
    int m_188;
    CGMapNameContext *m_view;
};

#endif
