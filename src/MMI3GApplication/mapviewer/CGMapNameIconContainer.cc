/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGMapNameIconD2Ev=0x0929d8d4 _ZN22CGMapNameIconContainerD1Ev=0x0929c7bc _ZN22CGMapNameIconContainerD0Ev=0x0929c730 _ZTV22CGMapNameIconContainer=0x09a00a04 _ZN7CHBListI18SGMapNameIconEntryED1Ev=0x0929c0e4 _ZN7CHBListI18SGMapNameIconEntryEixEi=0x0929c214 _ZNK7CHBListI18SGMapNameIconEntryEixEi=0x0929c840 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 __fpscr_values=0x09a61230 _Sin=0x080490c0 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a00a80"
#include "CGMapNameIconContainer.h"
#include "CHBTrace.h"

extern "C" double _Sin(double angle, unsigned quadrant);

extern const CHBTraceInfo traceContainer __asm__("d_09d85e64");
extern const char textEntry[] __asm__("s_09a00a9c");
extern int isStyleOfFirstIcon __asm__("d_09a5f2e0");

template <> CHBList<SGMapNameIconEntry>::~CHBList();
template <> SGMapNameIconEntry &CHBList<SGMapNameIconEntry>::operator[](int index);
template <> const SGMapNameIconEntry &CHBList<SGMapNameIconEntry>::operator[](int index) const;

template <> void hbListCopy<SGMapNameIconEntry>(SGMapNameIconEntry *to, const SGMapNameIconEntry *from, int count) __asm__("FUN_0929cf84");

template <> void hbListCopy<SGMapNameIconEntry>(SGMapNameIconEntry *to, const SGMapNameIconEntry *from, int count)
{
    bool isInvalid = !to || !from;
    if (isInvalid || count < 0)
        hbAssertFailed(51, mapNameFile);
    else
        while (count-- > 0)
            to[count] = from[count];
}

CGMapNameIconContainer::~CGMapNameIconContainer()
{
    for (int i = 0; i < m_entries.count(); i++) {
        if (m_entries[i].m_icon) {
            delete m_entries[i].m_icon;
            m_entries[i].m_icon = 0;
        }
    }
}

void CGMapNameIconContainer::draw(CGMapNameDrawContext *context, int pass, int isAll, void *target)
{
    if (isAll)
        drawEntries(context, pass, 0, target);
    else
        drawEntries(context, pass, -1, target);
}

CGMapStylePOI *CGMapNameIconContainer::firstStyle() const
{
    return m_entries.count() ? const_cast<CHBList<SGMapNameIconEntry> &>(m_entries)[0].m_style : 0;
}

void CGMapNameIconContainer::resetImages(CGMapNameDrawContext *context)
{
    m_target.forgetImage();
    m_target.release(context);
    for (int i = 0; i < m_entries.count(); i++)
        if (m_entries[i].m_icon)
            m_entries[i].m_icon->resetImages(context);
}

int CGMapNameIconContainer::isElement(unsigned long long tile, unsigned short element)
{
    const CHBList<SGMapNameIconEntry> &entries = m_entries;
    int isFound = 0;
    for (int i = entries.count() - 1; i >= 0; i--) {
        if (element == entries[i].m_element && tile == entries[i].m_tile) {
            isFound = 1;
            break;
        }
    }
    return isFound;
}

int CGMapNameIconContainer::indexOf(int globalHigh, int globalLow) const
{
    int i;
    for (i = m_entries.count() - 1; i >= 0; i--)
        if (globalHigh == m_entries[i].m_globalHigh && globalLow == m_entries[i].m_globalLow)
            break;
    return i;
}

int CGMapNameIconContainer::indexOf(unsigned long long tile, unsigned short element) const
{
    int i;
    for (i = m_entries.count() - 1; i >= 0; i--)
        if (element == m_entries[i].m_element && tile == m_entries[i].m_tile)
            break;
    return i;
}

void CGMapNameIconContainer::removeFrom(CGMapCollision *collision, void *names)
{
    const CHBList<SGMapNameIconEntry> &entries = m_entries;
    for (int i = 0; i < entries.count(); i++) {
        const SGMapNameIconEntry &entry = entries[i];
        unsigned short element = entries[i].m_element;
        collision->removeName(entry.m_tile, element, TypeContained, names);
    }
}

void CGMapNameIconContainer::displayBounds(SGMapNamePoint *from, SGMapNamePoint *to)
{
    SGMapNamePoint size;
    CGMapStylePOI *style = m_style;
    if (isStyleOfFirstIcon)
        style = entries()[0].m_style;
    SGMapNamePoint anchor;
    if (style && static_cast<CGMapStyleContainerIcon *>(style)->iconBounds(&size, &anchor, 1)) {
        *from = m_position - anchor;
        *to = *from + size;
    }
}

void CGMapNameIconContainer::trace()
{
    CHBTrace trace(&traceContainer);
    for (int i = 0; i < m_entries.count(); i++) {
        int tile = entries()[i].m_tile;
        unsigned short element = entries()[i].m_element;
        const int &globalLow = entries()[i].m_globalLow;
        const int &globalHigh = entries()[i].m_globalHigh;
        trace.info(textEntry, i, tile, element, globalLow, globalHigh);
    }
}

void CGMapNameIconContainer::rotatedBounds(CGMapNameRect *rect, int angle)
{
    double radians = angle * 3.14159265358979323846 / 180.0;
    float sine = _Sin(radians, 0);
    float cosine = _Sin(radians, 1);
    *rect = CGMapNameRect(SGMapNamePoint(0, 0), SGMapNameSize(0, 0));
    for (int i = 0; i < m_entries.count(); i++) {
        CGMapNameRect bounds(SGMapNamePoint(static_cast<int>(m_entries[i].m_position.x() * cosine - m_entries[i].m_position.y() * sine), static_cast<int>(m_entries[i].m_position.x() * sine + m_entries[i].m_position.y() * cosine)), SGMapNameSize(1, 1));
        rect->unite(bounds);
    }
}
