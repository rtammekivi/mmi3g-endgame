/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN25CGNavRouteMemoryContainerC1Ev=0x08158788 _ZN25CGNavRouteMemoryContainerC1EPK22CGNavRouteMemoryConfig=0x081586ec _ZN25CGNavRouteMemoryContainerC1ERKS_=0x08158928 _ZN25CGNavRouteMemoryContainerD1Ev=0x08153c24 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN16CGNavMetaDataMapC1Ev=0x08156edc _ZN16CGNavMetaDataMapC1ERKS_=0x08158914 _ZN13CNavSegmentIdC1Ev=0x083397bc _ZN13CNavSegmentIdC1ERKS_=0x083397d6 */
#include "CGNavRouteMemory.h"

extern const char s_POI[] __asm__("s_093ff128");
extern const char s_MEM[] __asm__("s_093ff130");
extern const char s_format[] __asm__("s_093ff138");
extern const char s_noTitle[] __asm__("s_093ff044");
int isLess(const CGNavRouteMemoryContainer &a, const CGNavRouteMemoryContainer &b) __asm__("FUN_081589e4");
CHBString generateRouteTitle(const CGNavRouteMemoryConfig *config, const CGNavRouteMemoryContainer &container) __asm__("FUN_08158b50");

void CGNavRouteMemoryContainer::getRouteInfo(CGNavRouteInfo &info) const
{
    info.m_id = m_id;
    info.m_title = m_title;
    info.m_icon = m_icon;
    info.m_size = m_route.size();
    info.m_isVisible = m_isVisible;
    info.m_isTrail = m_isTrail;
    info.m_segmentId = m_segmentId;
    if (info.m_size == 1) {
        info.m_hasDisplayText = m_route.at(0).m_details.hasDisplayText();
        info.m_isFromMemory = m_route.at(0).m_details.isFromMemory();
    } else {
        info.m_hasDisplayText = 0;
        info.m_isFromMemory = 0;
    }
}

CGNavRouteMemoryContainer::CGNavRouteMemoryContainer(const CGNavRouteMemoryConfig *config)
    : m_id(0), m_icon(-1), m_title(s_noTitle), m_isVisible(1), m_isTrail(0), m_config(config), m_creationTime(-1),
      m_lastChangeTime(-1), m_lastAccessTime(-1), m_changeCount(-1), m_accessCount(-1)
{
}

CGNavRouteMemoryContainer::CGNavRouteMemoryContainer()
    : m_id(0), m_icon(-1), m_title(s_noTitle), m_isVisible(1), m_isTrail(0), m_config(defaultConfig()), m_creationTime(-1),
      m_lastChangeTime(-1), m_lastAccessTime(-1), m_changeCount(-1), m_accessCount(-1)
{
}

CGNavRouteMemoryContainer &CGNavRouteMemoryContainer::operator=(const CGNavRouteMemoryContainer &other)
{
    m_id = other.m_id;
    m_route = other.m_route;
    m_icon = other.m_icon;
    m_title = other.m_title;
    m_metaData = other.m_metaData;
    m_isVisible = other.m_isVisible;
    m_isTrail = other.m_isTrail;
    m_segmentId = other.m_segmentId;
    m_creationTime = other.m_creationTime;
    m_lastChangeTime = other.m_lastChangeTime;
    m_lastAccessTime = other.m_lastAccessTime;
    m_changeCount = other.m_changeCount;
    m_accessCount = other.m_accessCount;
    return *this;
}

CGNavRouteMemoryContainer::CGNavRouteMemoryContainer(const CGNavRouteMemoryContainer &other)
    : m_id(other.m_id), m_route(other.m_route), m_icon(other.m_icon), m_title(other.m_title), m_metaData(other.m_metaData),
      m_isVisible(other.m_isVisible), m_isTrail(other.m_isTrail), m_segmentId(other.m_segmentId), m_config(other.m_config),
      m_creationTime(other.m_creationTime), m_lastChangeTime(other.m_lastChangeTime),
      m_lastAccessTime(other.m_lastAccessTime), m_changeCount(other.m_changeCount), m_accessCount(other.m_accessCount)
{
}

int isLess(const CGNavRouteMemoryContainer &a, const CGNavRouteMemoryContainer &b)
{
    int order = a.m_config->compare(a, b);
    return order > 0;
}

CHBString generateRouteTitle(const CGNavRouteMemoryConfig *, const CGNavRouteMemoryContainer &container)
{
    int size = container.m_route.size();
    if (size == 1) {
        CHBString prefix;
        if (container.m_route.at(0).m_details.hasDisplayText())
            prefix.append(CHBString(s_POI));
        if (container.m_route.at(0).m_details.isFromMemory())
            prefix.append(CHBString(s_MEM));
        return prefix + container.m_title;
    }
    CHBString suffix;
    suffix.format(s_format, size);
    return container.m_title + suffix;
}
