/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CGProvider.h"

void *CGProvider::findClient(int id)
{
    CGMutexLock lock(&m_mutex);
    CGProviderClientList &clients = m_clients;
    for (int i = m_clients.count() - 1; i >= 0; i--) {
        if (id == clients.at(i).m_id)
            return clients.at(i).m_client;
    }
    return 0;
}

void CGProvider::setArea(const CGPositionedArea &area)
{
    CGMutexLock lock(&m_mutex);
    m_history.add(area);
    m_position = positionOf(area, 0);
    updateArea();
}
