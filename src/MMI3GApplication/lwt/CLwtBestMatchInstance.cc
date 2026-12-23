/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: memcpy=0x08049910 _ZN15CLwtRankingListI18SLwtRankedLocationE6insertERKS0_RKj=0x08f10848 _ZN15CLwtRankingListI18SLwtRankedLocationE5clearEv=0x08f10d7a */
#include "CLwtBestMatchInstance.h"

static inline int isPositive(int value)
{
    return value > 0;
}

static inline int isDifferent(int first, int second)
{
    return first != second;
}

static inline int getInstanceIndex(int handle)
{
    int index = -1;
    if (isPositive(handle) & isDifferent(handle, CLwtBestMatchInstancePool::LastHandle))
        index = 0;
    return index;
}

int CLwtBestMatchInstancePool::createInstance()
{
    int handle = m_nextHandle++;
    int index = getInstanceIndex(handle);
    m_instances[index].m_request.reset();
    m_instances[index].m_search.reset();
    m_instances[index].m_ranking.m_list.clear();
    m_handles[getInstanceIndex(handle)] = handle;
    if (m_nextHandle == LastHandle)
        m_nextHandle = 1;
    return handle;
}

int CLwtBestMatchInstancePool::hasInstance(int handle) const
{
    return handle > 0 && m_handles[getInstanceIndex(handle)] == handle;
}

CLwtBestMatchInstance *CLwtBestMatchInstancePool::getInstance(int handle)
{
    CLwtBestMatchInstance *instance = 0;
    if (handle > 0) {
        if (hasInstance(handle))
            instance = &m_instances[getInstanceIndex(handle)];
        return instance;
    }
    return 0;
}

int CLwtTBMRankingList::insertText(const char *text, const char *refinement, unsigned cost, SLwtRankedLocation location)
{
    enum { LastItem = CLwtRankingList<SLwtRankedLocation>::MaximumAmount - 1 };

    int amount = m_list.m_amount;
    int index;
    if (amount > LastItem && m_list.m_costs[amount - 1] > cost)
        index = m_list.m_values[amount - 1].m_postalCode;
    else if (amount <= LastItem)
        index = amount;
    else
        return 0;
    location.m_postalCode = index;
    location.m_street = index;
    copyLitText(m_texts[index][0], text, TextSize);
    if (refinement)
        copyLitText(m_texts[index][1], refinement, TextSize);
    else
        location.m_street = -1;
    return m_list.insert(location, cost);
}
