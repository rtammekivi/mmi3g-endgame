/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-implicit-templates -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN14SLwtNameResultC1Ev=0x08301d88 _ZN15CLwtRankingListI18SLwtRankedLocationE6insertERKS0_RKj=0x08f10848 _ZNK15CLwtRankingListI18SLwtRankedLocationE9getAmountEv=0x08f1081c _ZNK15CLwtRankingListI18SLwtRankedLocationE7getCostEi=0x08f11838 _ZNK15CLwtRankingListI18SLwtRankedLocationE8getValueEi=0x08f11c90 memcpy=0x08049910 */
#include "CLwtLitAccess.h"
#include "CLwtTryBestMatchPlus.h"
#include "lwtTracing.h"

enum { StateIdle = 34, TickMilliseconds = 10 };

int navTime() __asm__("FUN_08e882c4");

extern int lwtTraceLevel __asm__("d_09a5c158");
extern const char s_0991f09c[] __asm__("s_0991f09c");
extern const char s_0991f0f0[] __asm__("s_0991f0f0");
extern const char s_0991f128[] __asm__("s_0991f128");
extern const char s_0991f338[] __asm__("s_0991f338");
extern const char s_0991f364[] __asm__("s_0991f364");
extern const char s_0991f3a0[] __asm__("s_0991f3a0");
extern const char s_0991f3f0[] __asm__("s_0991f3f0");
extern int isUmlautSearched __asm__("d_09a5c154");

int CLwtTryBestMatchPlus::findCity()
{
    enum { MaximumCost = 30, FeatureSorted = 1 << 5 };

    int isFound = 0;
    int start = navTime();
    m_startTicks = isFound;
    lwtTrace(lwtTraceInfo, s_0991f338);
    swapRankings();
    if (m_instance->m_search.m_type == StateIdle && (m_instance->m_request.m_columns[ColumnPostalCode].m_text[0] || m_instance->m_search.m_columns[ColumnCity].m_text[0])) {
        unsigned limit = 0xffffffff;
        unsigned firstCost = 0;
        if (!m_instance->m_request.m_columns[ColumnPostalCode].m_text[0]) {
            if (m_ranking->m_list.getAmount() > 0 && m_ranking->m_list.getCost(0) == 0) {
                limit = 1;
                firstCost = 1;
            }
        } else if (m_ranking->m_list.getAmount() > 0) {
            CLwtRankingList<SLwtRankedLocation> &list = m_ranking->m_list;
            limit = list.getCost(list.getAmount() - 1) + 1;
        }
        int separator = m_matcher->m_separator;
        int index = 0;
        if ((unsigned)m_pool->getLowestValue(0) >> 5 & 1 && !isList(m_instance->m_request.m_columns[ColumnPostalCode].m_text))
            m_matcher->m_separator = ',';
        do {
            SLwtRankedLocation location;
            unsigned cost = firstCost + 1;
            int isSelected = 0;
            if (m_ranking->m_list.getAmount() == 0) {
                m_instance->m_search.m_type = ColumnCountry;
                if (getLwtLitAccess()->search(&m_instance->m_search, 1)) {
                    location.m_city = location.m_postalCode = location.m_street = location.m_stateCity = -1;
                    location.m_state.reset();
                    if (m_ranking->m_list.insert(location, 0)) {
                        index = m_ranking->m_list.getAmount() - 1;
                        isSelected = 1;
                    }
                }
            } else if (index < m_ranking->m_list.getAmount()) {
                cost = m_ranking->m_list.getCost(index);
                if (cost < limit && m_ranking->goToItem(index, ColumnCity, ColumnCity, 0))
                    isSelected = 1;
            }
            if (isSelected) {
                if (cost <= firstCost || isUmlautSearched) {
                    m_instance->m_search.m_columns[ColumnPostalCode].m_text[0] = 0;
                } else {
                    switch (m_instance->m_request.m_columns[ColumnPostalCode].m_text[0]) {
                    case '\xc4':
                        m_instance->m_search.m_columns[ColumnPostalCode].m_text[0] = 'A';
                        break;
                    case '\xd6':
                        m_instance->m_search.m_columns[ColumnPostalCode].m_text[0] = 'O';
                        break;
                    case '\xdc':
                        m_instance->m_search.m_columns[ColumnPostalCode].m_text[0] = 'U';
                        break;
                    default:
                        m_instance->m_search.m_columns[ColumnPostalCode].m_text[0] = m_instance->m_request.m_columns[ColumnPostalCode].m_text[0];
                        break;
                    }
                    m_instance->m_search.m_columns[ColumnPostalCode].m_text[1] = 0;
                }
                m_ranking->setPostalCode(m_instance->m_search.m_columns[ColumnPostalCode].m_text);
                m_nextRanking->setPostalCode(m_instance->m_search.m_columns[ColumnPostalCode].m_text);
                location = m_ranking->m_list.getValue(index);
                char first = m_instance->m_search.m_columns[ColumnPostalCode].m_text[0];
                if (m_ranking->goToItem(index, ColumnCity, ColumnPostalCode, 0)) {
                    m_instance->m_search.m_columns[ColumnPostalCode].m_text[0] = first;
                    if (fillRankingListCities(m_instance->m_request.m_columns[ColumnPostalCode].m_text, cost, MaximumCost, location))
                        isFound = 1;
                }
            }
            index++;
        } while (index < m_ranking->m_list.getAmount());
        m_matcher->m_separator = separator;
        if (isFound && m_nextRanking->goToItem(0, ColumnPostalCode, ColumnPostalCode, 1)) {
            copyLitText(m_instance->m_result.m_columns[ColumnPostalCode].m_text, m_instance->m_search.m_columns[ColumnPostalCode].m_text, TextSize);
            m_instance->m_result.m_type = ColumnPostalCode;
        }
        m_cityTicks = navTime() - start;
        lwtTrace(lwtTraceInfo, s_0991f364, m_cityTicks * TickMilliseconds);
        m_instance->m_search.m_type = StateIdle;
    } else if (m_instance->m_search.m_type != StateIdle) {
        lwtTrace(lwtTraceInfo, s_0991f3a0);
    } else {
        lwtTrace(lwtTraceInfo, s_0991f3f0);
    }
    return isFound;
}

int CLwtTryBestMatchPlus::fillRankingListCities(const char *name, unsigned cost, unsigned maximum, SLwtRankedLocation location)
{
    int isInserted = 0;
    const char *text;
    int amount;
    if (m_instance && m_nextRanking && m_ranking && m_expander) {
        int index = 0;
        int first = m_instance->m_search.m_columns[ColumnCity].m_text[0] ? 0 : m_instance->m_search.m_columns[ColumnPostalCode].m_text[0];
        amount = m_pool->getResultAmount();
        m_matcher->reset();
        unsigned textAmount = m_expander->expand(name);
        m_matcher->m_isPrefix = 1;
        CISLitSearch *search = m_pool->getSearch();
        if (search) {
            int hasRefinements = 0;
            int hasNextRefinements = 0;
            text = search->getFirstText(&hasRefinements, 0, 0, 0, 0, 0);
            char city[TextSize];
            copyLitText(city, text, TextSize);
            text = search->getNextText(&hasNextRefinements, 0, 0, 0, 0, 0);
            while (index < amount) {
                unsigned best = maximum;
                for (unsigned i = 0; i < textAmount; i++) {
                    unsigned value = m_matcher->getDistance(m_expander->getText(i), city, text, i, maximum);
                    if (value < best)
                        best = value;
                }
                unsigned distance = best + cost;
                if (distance < maximum) {
                    unsigned limit = m_nextRanking->m_list.getAmount() >= CLwtRankingList<SLwtRankedLocation>::MaximumAmount ? m_nextRanking->m_list.getCost(CLwtRankingList<SLwtRankedLocation>::MaximumAmount - 1) : distance + 1;
                    if (distance < limit) {
                        location.m_postalCode = index;
                        if (hasRefinements) {
                            copyLitText(m_instance->m_search.m_columns[ColumnPostalCode].m_text, city, TextSize);
                            m_instance->m_search.m_columns[ColumnRefinement].m_text[0] = 0;
                            m_instance->m_search.m_type = ColumnRefinement;
                            if (m_pool->prepare(&m_instance->m_search, 1)) {
                                int refinements = m_pool->getResultAmount();
                                if (refinements > 0) {
                                    for (int i = 0; i < refinements; i++) {
                                        location.m_street = i;
                                        SLwtNameResult result;
                                        if (getLwtLitAccess()->getText(i, 0, 0, &result, 0, 0)) {
                                            if (m_nextRanking->insertText(city, result.m_name, distance, location))
                                                isInserted = 1;
                                        } else {
                                            lwtTrace(lwtTraceInfo, s_0991f09c, i, city);
                                        }
                                    }
                                    if (lwtTraceLevel > 2)
                                        lwtTrace(lwtTraceInfo, s_0991f0f0, city, index, refinements, distance);
                                }
                            }
                            m_instance->m_search.m_columns[ColumnRefinement].m_text[0] = 0;
                            m_instance->m_search.m_columns[ColumnPostalCode].m_text[0] = first;
                            m_instance->m_search.m_columns[ColumnPostalCode].m_text[1] = 0;
                            m_instance->m_search.m_type = ColumnPostalCode;
                            if (m_pool->prepare(&m_instance->m_search, 1)) {
                                search = m_pool->getSearch();
                                search->enter(index + 1);
                            }
                        } else {
                            location.m_street = -1;
                            if (m_nextRanking->insertText(city, 0, distance, location)) {
                                if (lwtTraceLevel > 2)
                                    lwtTrace(lwtTraceInfo, s_0991f128, city, index, distance);
                                isInserted = 1;
                            }
                        }
                    }
                }
                index++;
                copyLitText(city, text, TextSize);
                hasRefinements = hasNextRefinements;
                text = search->getNextText(&hasNextRefinements, 0, 0, 0, 0, 0);
            }
        }
    }
    return isInserted;
}
