/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-implicit-templates -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN18CLwtTBMRankingListC1Ev=0x08f14328 _ZN15CLwtRankingListI18SLwtRankedLocationEC1Ev=0x08f142e4 */
#include "CLwtBestMatchInstance.h"

CLwtTBMRankingList::CLwtTBMRankingList()
    : m_columns(0), m_target(0), m_pool(0)
{
    m_city[0] = 0;
    m_postalCode[0] = 0;
    m_street[0] = 0;
    m_texts[0][0][0] = 0;
}
