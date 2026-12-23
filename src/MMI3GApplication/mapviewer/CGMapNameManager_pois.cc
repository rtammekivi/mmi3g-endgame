/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-cse-skip-blocks -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN13CGMapNameIconC1Ev=0x0929d838 _ZN24CGMapNameHighlightedIconC1Ev=0x0929d380 _ZN22CGMapNameIconContainerC1Ev=0x0929c1bc _ZN13CGMapNameRectC1Ev=0x080bbd60 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameCollection.h"
#include "CGMapNameIconContainer.h"
#include "CGMapNameManager.h"

class CGMapNameHighlightedIcon : public CGMapNameIcon {
public:
    CGMapNameHighlightedIcon();

private:
    int m_124[5];
};

class CGMapStyleHandler {
public:
    int m_0[386];
    unsigned m_maximumCounts[39];

    CGMapStylePOI *containerStyle() { return &m_containerStyle; }

private:
    CGMapStylePOI m_containerStyle;
};

extern const CHBTraceInfo traceFindPoiPositions __asm__("d_09d85b5c");
extern int isStyleOfFirstIcon __asm__("d_09a5f2e0");
extern const char s_099fec90[] __asm__("s_099fec90");
extern const char s_099fecc4[] __asm__("s_099fecc4");
extern const char s_099fecd0[] __asm__("s_099fecd0");

inline void CGMapNameManager::markSource(const SGMapNameSource &source, int isPlaced)
{
    m_collection->markSource(source, isPlaced);
}

static inline bool lacksKind(unsigned kinds, int kind) { return !((kinds >> kind) & 1); }

inline int CGMapNameManager::isCombinable(const CGMapNameIcon *icon, const CGMapNameIcon *other, const CGMapNameIconContainer *container)
{
    CGMapStylePOI *style = icon->m_style;
    return style == other->m_style || (container && style == container->firstStyle() && container->iconCount() < icon->m_style->maximumIconCount());
}

int CGMapNameManager::findPoiPositions(CGMapNameContext *view)
{
    CHBTrace trace(&traceFindPoiPositions);
    trace.info(s_099fec90, m_names[CategoryPoi].count(), m_names[CategoryPoi].shownCount());
    if (!m_visibleKinds[CategoryPoi])
        return 1;
    SGMapNameSource *source;
    const CGMapNameRect &area = view->bufferRect();
    if (lacksKind(m_progress, CategoryPoi)) {
        m_collection->startPois(m_isPoiSearchLimited ^ 1, area);
        m_progress |= 1 << CategoryPoi;
    }
    unsigned maximumCount = m_styles->m_maximumCounts[CategoryPoi];
    int isTimeLeft = view->isTimeLeft();
    while (isTimeLeft == 1 && (source = m_collection->nextPoi(view, m_isPoiSearchLimited ^ 1, area)) &&
           m_names[CategoryPoi].shownCount() < maximumCount) {
        CGMapNameIcon *icon = source->m_state == 2 ? new CGMapNameHighlightedIcon : new CGMapNameIcon;
        CGMapNameIcon *name = icon;
        if (icon) {
            trace.info(s_099fecc4, source->m_state == 1);
            icon->m_type = CategoryPoi;
            icon->set(view, *source);
            int isMerged = 0;
            if (m_density && ((isStyleOfFirstIcon && icon->m_style->isGrouped()) || m_styles->containerStyle()->isVisible()) && !source->m_state &&
                !icon->m_state && icon->m_style && icon->m_style->maximumIconCount() != -1 && !icon->m_isRemoved) {
                CGMapNameRect rect;
                icon->boundingRect(rect, 0);
                rect.setHeight(rect.height() + 2 * m_margin);
                rect.setWidth(rect.width() + 2 * m_margin);
                rect.setPosition(SGMapNamePoint(rect.x() - m_margin, rect.y() - m_margin));
                for (CGMapNameIcon *other = (CGMapNameIcon *)m_names[CategoryPoi].m_first; other; other = (CGMapNameIcon *)other->m_next) {
                    CGMapNameIconContainer *container = (CGMapNameIconContainer *)other->container();
                    if ((!isStyleOfFirstIcon || isCombinable(icon, other, container)) &&
                        other->overlaps(0, rect) && !other->m_state && !other->m_isRemoved) {
                        if (container) {
                            container->addIcon(view, icon, m_modes[CategoryPoi]);
                            collisions()->remove(icon);
                            delete icon;
                        } else {
                            container = new CGMapNameIconContainer;
                            if (container) {
                                container->setStyle(m_styles->containerStyle());
                                container->addIcon(view, other, m_modes[CategoryPoi]);
                                container->addIcon(view, icon, m_modes[CategoryPoi]);
                                m_names[CategoryPoi].remove(other);
                                m_names[CategoryPoi].append(container);
                                other->release(m_device);
                                collisions()->remove(icon);
                                collisions()->remove(other);
                                markHidden(icon);
                                delete icon;
                                delete other;
                                showName(container);
                            }
                        }
                        markSource(*source, 1);
                        name = 0;
                        isMerged = 1;
                        break;
                    }
                }
            }
            if (isMerged)
                continue;
            {
                int isPlaced;
                if (m_state == StatePoi || m_state == StateTarget) {
                    isPlaced = 1;
                } else {
                    int isSelected = source->m_state == 1;
                    isPlaced = name->place(view, 0, *m_drawnTypes, m_modes[CategoryPoi], isSelected);
                    trace.info(s_099fecd0, isPlaced);
                }
                if (isPlaced && m_names[CategoryPoi].append(name)) {
                    name->addCollisions(collisions());
                    name->m_state = source->m_state;
                    markShown(name);
                    markSource(*source, 1);
                } else {
                    delete name;
                    markSource(*source, 0);
                }
            }
        }
        isTimeLeft = view->isTimeLeft();
    }
    trace.info(s_099fec90, m_names[CategoryPoi].count(), m_names[CategoryPoi].shownCount());
    return isTimeLeft;
}
