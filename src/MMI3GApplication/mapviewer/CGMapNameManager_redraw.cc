/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameManager.h"
#include "CGMapNameTopTargetTMC.h"

class CGMapStyleHandler {
public:
    int isHidden(int naming) const { return !((m_namingAttributes[naming] >> 8) & 1); }

    int m_0[570];
    int m_namingAttributes[13];
};

inline int CGMapNameTopTargetTMC::isSelected(const SGMapNameKey &key) const
{
    return m_id == key.m_category && (m_id || m_index == key.m_number);
}

void CGMapNameManager::redraw(int category)
{
    if (!m_modes[category]) {
        m_device->draw50(category);
        if (category == CategoryPoi && *m_finished && *m_pending) {
            int isFound = 0;
            CGMapNameIcon *icon;
            for (icon = (CGMapNameIcon *)m_names[CategoryPoi].m_first; icon; icon = (CGMapNameIcon *)icon->m_next) {
                if (icon->isShown() && !icon->container()) {
                    bool isSelected = icon->globalLow() == *m_finished && icon->globalHigh() == *m_pending;
                    icon->draw(m_device, modeOf(CategoryPoi), isSelected, (void *)m_styles->isHidden(CategoryPoi));
                    isFound = isFound || isSelected;
                }
            }
            for (icon = (CGMapNameIcon *)m_names[CategoryPoi].m_first; icon; icon = (CGMapNameIcon *)icon->m_next) {
                if (icon->isShown()) {
                    CGMapNameIconContainer *container = (CGMapNameIconContainer *)icon->container();
                    if (container) {
                        int isHidden = m_styles->isHidden(CategoryPoi);
                        container->drawEntries(m_device, modeOf(CategoryPoi), isFound ? -1 : container->indexOf(*m_pending, *m_finished),
                                               (void *)isHidden);
                    }
                }
            }
        } else {
            for (CGMapName *name = m_names[category].first(); name; name = !name ? m_names[category].first() : name->m_next) {
                if (name->isShown())
                    name->draw(m_device, m_modes[category], category == 9 && ((CGMapNameTopTargetTMC *)name)->isSelected(m_target),
                               (void *)m_styles->isHidden(category));
            }
        }
    }
    if (m_modes[category] == 1) {
        for (CGMapName *name = m_names[category].first(); name; name = !name ? m_names[category].first() : name->m_next) {
            if (name->isShown())
                name->draw(m_device, m_modes[category], 0, (void *)m_styles->isHidden(category));
        }
    }
}
