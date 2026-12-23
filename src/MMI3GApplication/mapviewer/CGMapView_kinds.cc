/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN7CHBListI16CGMapObjectStateEC1Ev=0x08d32668 _ZN7CHBListI16CGMapObjectStateED1Ev=0x08123080 _ZN7CHBListI16CGMapObjectStateE6insertEiiPKS0_=0x08124450 _Z18pthread_mutex_lockPi=0x0804c770 _Z20pthread_mutex_unlockPi=0x0804bd28 */
#include "CGMapView.h"

template <> void CHBList<CGMapObjectState>::insert(int index, int count, const CGMapObjectState *states);

void CGMapView::setKindVisible(int kind, unsigned id, int state)
{
    enum { Object = 3, Borders = 4, Streets = 5, Towns = 8, Areas = 55, Symbols = 56 };
    enum { MaximumObjectId = 178 };

    switch (kind) {
    case Object:
        if (id <= MaximumObjectId && m_window.m_surface) {
            CGMapObjectState object;
            object.m_state = state;
            object.m_id = id;
            CHBList<CGMapObjectState> states;
            states.insert(states.count(), 1, &object);
            m_window.m_surface->scene()->setObjectStates(states);
        }
        break;
    case Borders:
        m_scene.setKindVisible(CGMapScene::BorderKind, state);
        break;
    case Streets:
        m_scene.setKindVisible(CGMapScene::StreetKind, state);
        break;
    case Towns:
        m_scene.setKindVisible(CGMapScene::TownKind, state);
        m_scene.setKindVisible(CGMapScene::CityKind, state);
        break;
    case Areas:
        m_scene.setKindVisible(CGMapScene::AreaKind, state);
        break;
    case Symbols:
        m_scene.setKindVisible(CGMapScene::SymbolKind, state);
        break;
    default:
        if (m_styles.setKindState(kind, id, state) == 1)
            contentChanged(0);
        break;
    }
}
