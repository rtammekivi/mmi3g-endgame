/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN19CGMapNameStreetSignC1ER21SGMapStreetSignSource=0x09291500 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameCollection.h"
#include "CGMapNameManager.h"
#include "CGMapNameStreetSign.h"

extern const CHBTraceInfo traceFindPresortedStreetSign __asm__("d_09d85af0");

void CGMapNameManager::placeStreetSign(CGMapNameContext *view, SGMapStreetSignSource *source)
{
    CHBTrace trace(&traceFindPresortedStreetSign);
    if (!m_visibleKinds[2])
        return;
    int isPlaced = 0;
    CGMapNameStreetSign *name = (CGMapNameStreetSign *)m_names[2].find(source->m_id);
    if (name && name->CGMapName::isShown())
        return;
    if (hasInt(m_updatedKinds, 2) && name && name->refresh(view, m_changes, source, m_device, (CGMapNameTileSource *)m_collection, m_newFlags.m_hasSigns)) {
        showName(name);
        isPlaced = 1;
    }
    if (hasInt(m_newKinds, 2) && !isPlaced) {
        int isNew = 0;
        if (!((SGMapNameKindFlags &)m_updatedKinds).m_hasSigns & (name != 0)) {
            isPlaced = name->show(view, (int)m_collection, m_tiles, *source, m_device, m_modes[2]);
        } else {
            isNew = 1;
            name = new CGMapNameStreetSign(*source);
            if (name) {
                name->m_type = 2;
                name->set(*source);
                if (name->update(view, (int)m_collection, *source, m_modes[2]))
                    isPlaced = 1;
            }
        }
        if (name) {
            if (isPlaced && (!isNew || m_names[2].append(name)))
                showName(name);
            else if (isNew)
                delete name;
        }
    }
}
