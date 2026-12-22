/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListIlEC2Ev=0x08099b5c _ZN17CNavCriterionListC1Ellllllllll=0x08598eb4 _ZN17CNavPoiFilterBaseC2Ev=0x08598e64 _ZTV13CNavPoiOption=0x09574e58 _ZTV13CNavPoiFilter=0x09574e38 _ZN13CNavPoiFilterC1ERK7CHBListIlERK11CNavPoiAreaRK13CNavPoiOptionS9_S9_S9_S9_S9_S9_=0x08599190 */
#include "CNavPoiFilter.h"

CNavCriterionList::CNavCriterionList(long first, long second, long third, long fourth, long fifth, long sixth, long seventh,
                                     long eighth, long ninth, long tenth)
{
    long values[10];
    hbMemset(values, 0, sizeof(values));
    values[0] = first;
    values[1] = second;
    values[2] = third;
    values[3] = fourth;
    values[4] = fifth;
    values[5] = sixth;
    values[6] = seventh;
    values[7] = eighth;
    values[8] = ninth;
    values[9] = tenth;
    for (int i = 0; i < 10 && values[i]; i++)
        append(values[i]);
}

CNavPoiFilter::CNavPoiFilter(const CHBList<long> &criteria, const CNavPoiArea &area, const CNavPoiOption &first,
                             const CNavPoiOption &second, const CNavPoiOption &third, const CNavPoiOption &fourth,
                             const CNavPoiOption &fifth, const CNavPoiOption &sixth, const CNavPoiOption &seventh)
{
    m_criteria.resize(0, 0);
    m_criteria = criteria;
    m_area = area.m_type;
    m_location = area.m_location;
    CNavPoiOption options[7] = {first, second, third, fourth, fifth, sixth, seventh};
    m_resultCriteria.resize(0, 0);
    for (int i = 0; i < 7; i++) {
        switch (options[i].getType()) {
        case NAV_POI_RADIUS:
            m_radius = options[i].getValue();
            break;
        case NAV_POI_MAXIMUM:
            m_maximum = options[i].getValue();
            break;
        case NAV_POI_CORRIDOR:
            m_corridor = options[i].getValue();
            break;
        case NAV_POI_RESULT_CRITERION:
            m_resultCriteria.append(options[i].getValue());
            break;
        }
    }
}
