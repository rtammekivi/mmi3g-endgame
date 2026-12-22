/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
/* asmtree-syms: _ZN13CNavSemaphoreC1Ev=0x082014ac _ZN13SGrmWayNumberC1Ev=0x08201500 _ZN17CGrmWayNumberPoolC1Ev=0x08201544 memcpy=0x08049910 */
#include "CGrmWayNumberPool.h"

CGrmWayNumberPool::CGrmWayNumberPool()
{
    for (int i = 0; i < NumberOfWays; i++)
        m_ways[i].m_number = i + 20;
}

int CGrmWayNumberPool::findNumber(int number) const
{
    int index = -1;
    for (int i = 0; i < NumberOfWays; i++) {
        if (m_ways[i].m_number == number) {
            index = i;
            break;
        }
    }
    return index;
}

void CGrmWayNumberPool::release(int number)
{
    if (!m_semaphore.enterFailed()) {
        int index = findNumber(number);
        if (index >= 0) {
            m_ways[index].m_active = 0;
            m_ways[index].m_used = 0;
        }
        m_semaphore.leave();
    }
}

void CGrmWayNumberPool::deactivate(int number)
{
    if (!m_semaphore.enterFailed()) {
        int index = findNumber(number);
        if (index >= 0)
            m_ways[index].m_active = 0;
        m_semaphore.leave();
    }
}

void CGrmWayNumberPool::setId(int number, int id)
{
    if (m_semaphore.enter()) {
        int index = findNumber(number);
        if (index >= 0)
            m_ways[index].m_id = id;
        m_semaphore.leave();
    }
}

int CGrmWayNumberPool::getId(int number)
{
    int id = 0;
    if (m_semaphore.enter()) {
        int index = findNumber(number);
        if (index >= 0)
            id = m_ways[index].m_id;
        m_semaphore.leave();
    }
    return id;
}

int CGrmWayNumberPool::findId(int id) const
{
    int index = -1;
    for (int i = 0; i < NumberOfWays; i++) {
        if (m_ways[i].m_id == id) {
            index = i;
            break;
        }
    }
    return index;
}

int CGrmWayNumberPool::getScoutParameter(int id, SGrmScoutParameter *parameter)
{
    int found = 0;
    if (m_semaphore.enter()) {
        int index = findId(id);
        if (index >= 0) {
            const SGrmWayNumber &way = m_ways[index];
            const SGrmScoutParameter &stored = way.m_scoutParameter;
            if (way.m_scoutParameter.m_start || way.m_scoutParameter.m_destination) {
                *parameter = stored;
                found = 1;
            }
        }
        m_semaphore.leave();
    }
    return found;
}
