/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN7CHBListIP9CGMapNameEixEi=0x0805f3e4 _ZN7CHBListIP9CGMapNameE6resizeEiRKS1_=0x080774b0 _ZN7CHBListIP9CGMapNameE6insertEiiPKS1_=0x0805f480 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameCollection.h"
#include "CGMapNameManager.h"

template <> CGMapName *&CHBList<CGMapName *>::operator[](int index);
template <> void CHBList<CGMapName *>::resize(int n, CGMapName *const &value);
template <> void CHBList<CGMapName *>::insert(int index, int n, CGMapName *const *values);

class CGMapNameStyle {
public:
    int m_0[307];
    int m_isSortedByAngle;
};

static inline unsigned squaredDistance(const SGMapNamePoint &to, const SGMapNamePoint &from)
{
    int x = from.x() - to.x();
    int y = from.y() - to.y();
    return x * x + y * y;
}

void CGMapNameManager::collectItems(CGMapNameContext *view, SGMapNameKinds kinds)
{
    m_selectedItem = -1;
    int isActive = m_state == StatePoi || m_state == StateRoute;
    if (isActive) {
        SGMapNamePoint from(0, 0);
        SGMapNamePoint to(0, 0);
        if (m_circle.m_kind != SGMapSelectionCircle::KindNone) {
            if (m_circle.m_kind == SGMapSelectionCircle::KindCircle)
                m_center = SGMapNamePoint(m_circle.m_x, m_circle.m_y);
            if (m_circle.m_kind == SGMapSelectionCircle::KindRect) {
                from = SGMapNamePoint(m_circle.m_x, m_circle.m_y);
                to = SGMapNamePoint(m_circle.m_radius, m_circle.m_16);
                m_center = SGMapNamePoint((to.x() + from.x()) / 2, (to.y() + from.y()) / 2);
                view->toGeo(from);
                view->toGeo(to);
            }
            view->toGeo(m_center);
        }
        m_items.resize(0, 0);
        int isSortedByAngle = 1;
        if (hasInt(kinds, CategoryPoi)) {
            if (view->m_style)
                isSortedByAngle = view->m_style->m_isSortedByAngle;
        } else {
            isSortedByAngle = 0;
        }
        for (int type = 0; kinds; type++) {
            if (kinds & (1 << type)) {
                for (CGMapName *name = m_names[type].m_first; name; name = name->m_next) {
                    if (type == CategoryPoi && ((CGMapNameIcon *)name)->m_state == CGMapNameIcon::StateHidden)
                        continue;
                    unsigned distance = 0xffffffff;
                    int isInside = 0;
                    if (m_circle.m_kind == SGMapSelectionCircle::KindCircle) {
                        distance = squaredDistance(m_center, name->position());
                        isInside = distance <= m_distance;
                    }
                    if (m_circle.m_kind == SGMapSelectionCircle::KindRect) {
                        distance = squaredDistance(m_center, name->position());
                        isInside = from.x() <= name->position().x() && to.x() >= name->position().x() && from.y() <= name->position().y() &&
                                   to.y() >= name->position().y();
                    }
                    if (isInside) {
                        int index = 0;
                        if (!isSortedByAngle) {
                            for (; index < m_items.count(); index++) {
                                if (distance < squaredDistance(m_center, m_items[index]->position()))
                                    break;
                            }
                        } else {
                            double angle = name->angle(m_center);
                            for (; index < m_items.count(); index++) {
                                if (m_items[index]->angle(m_center) > angle)
                                    break;
                            }
                        }
                        CGMapName *item = name;
                        m_items.insert(index, 1, &item);
                    }
                }
            }
            kinds &= ~(1 << type);
        }
        m_selectedItem = m_items.count() > 0 ? 0 : -1;
        setSelectedItem(m_selectedItem);
    }
}
