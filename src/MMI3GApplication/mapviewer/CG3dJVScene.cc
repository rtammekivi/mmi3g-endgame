/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZTV11CG3dJVScene=0x093cb050 _ZN11CG3dJVSceneC1Ev=0x080bee64 _ZN14CG3dJVDrawListC1Ev=0x080c3d8c */
#include "CG3dJVScene.h"

CG3dJVScene::CG3dJVScene() : m_objects(0), m_maneuver(0), m_nextManeuver(0)
{
    m_type = 0;
    m_isValid = 0;
    m_isTunnel = 0;
    m_isNextTunnel = 0;
}

void CG3dJVScene::clear()
{
    CG3dJVSegmentBase *object = m_objects;
    while (object) {
        CG3dJVSegmentBase *next = object->m_next;
        object->release();
        object = next;
    }
    m_maneuver = m_nextManeuver = 0;
    m_isTunnel = 0;
    m_isNextTunnel = 0;
    m_objects = 0;
    m_drawList.clear();
    m_isValid = 0;
}

void CG3dJVScene::draw(const CGMapSymbolicJVStyleDB *style, const void *material, const void *options)
{
    CG3dJVSegmentBase *object;
    for (object = m_objects; object; object = object->m_next)
        object->m_isDrawn = 0;
    for (object = m_objects; object; object = object->m_next)
        object->draw(style, options);
    m_drawList.draw(material);
}

void CG3dJVScene::add(CG3dJVSegmentBase *object)
{
    if (!m_objects) {
        m_objects = object;
    } else {
        CG3dJVSegmentBase *last = m_objects;
        for (;;) {
            CG3dJVSegmentBase *next = last->m_next;
            if (!next) {
                last->m_next = object;
                break;
            }
            last = next;
        }
    }
}
