/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-implicit-templates -Isrc/MMI3GApplication/isdb */
#include "CLwtBestMatchInstance.h"

static inline int isSame(const CISLitLocation &first, const CISLitLocation &second)
{
    int result = 0;
    if (first.m_block == second.m_block && static_cast<unsigned short>(first.m_index) == static_cast<unsigned short>(second.m_index))
        result = 1;
    return result;
}

int CLwtTBMRankingList::containsLocation(const SLwtRankedLocation &location, int column) const
{
    int result = 0;
    if (column >= 1 && column <= 5) {
        for (int i = 0; !result && i < m_list.m_amount; i++) {
            result = 1;
            switch (column) {
            case 5:
                result = result && m_list.m_values[i].m_stateCity == location.m_stateCity;
            case 4:
                result = result && isSame(m_list.m_values[i].m_state, location.m_state);
            case 3:
                result = result && m_list.m_values[i].m_street == location.m_street;
            case 2:
                result = result && m_list.m_values[i].m_postalCode == location.m_postalCode;
            case 1:
                result = result && m_list.m_values[i].m_city == location.m_city;
            }
        }
    }
    return result;
}
