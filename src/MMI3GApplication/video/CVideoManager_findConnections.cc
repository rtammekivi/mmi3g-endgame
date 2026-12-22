/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#include "CVideoManager.h"

void CVideoManager::findConnections(const unsigned char &source, const unsigned char &sink, CVideoConnectionList &connections)
{
    connections.resize(0);
    if (source == VIDEO_ANY) {
        if (sink == VIDEO_ANY) {
            for (int i = 0; i < m_connections.count(); i++)
                connections.add(m_connections[i]);
        } else {
            for (int i = 0; i < m_connections.count(); i++) {
                if (m_connections[i]->sink() == sink)
                    connections.add(m_connections[i]);
            }
        }
    } else {
        if (sink == VIDEO_ANY) {
            for (int i = 0; i < m_connections.count(); i++) {
                if (m_connections[i]->source() == source)
                    connections.add(m_connections[i]);
            }
        } else {
            for (int i = 0; i < m_connections.count(); i++) {
                if (m_connections[i]->source() == source && m_connections[i]->sink() == sink)
                    connections.add(m_connections[i]);
            }
        }
    }
}
