/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-implicit-templates -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN15CLwtRankingListI18SLwtRankedLocationE5clearEv=0x08f10d7a _ZN15CLwtRankingListI18SLwtRankedLocationE6insertERKS0_RKj=0x08f10848 _ZNK15CLwtRankingListI18SLwtRankedLocationE9getAmountEv=0x08f1081c _ZNK15CLwtRankingListI18SLwtRankedLocationE7getCostEi=0x08f11838 _ZNK15CLwtRankingListI18SLwtRankedLocationE8getValueEi=0x08f11c90 memcpy=0x08049910 */
#include "CLwtLitAccess.h"
#include "CLwtTryBestMatchPlus.h"
#include "lwtTracing.h"

enum { StateIdle = 34, TickMilliseconds = 10 };

int navTime() __asm__("FUN_08e882c4");

extern int lwtTraceLevel __asm__("d_09a5c158");
extern const char s_0991f1e4[] __asm__("s_0991f1e4");
extern const char s_0991f210[] __asm__("s_0991f210");
extern const char s_0991f228[] __asm__("s_0991f228");
extern const char s_0991f250[] __asm__("s_0991f250");
extern const char s_0991f270[] __asm__("s_0991f270");
extern const char s_0991f2ac[] __asm__("s_0991f2ac");
extern const char s_0991f2fc[] __asm__("s_0991f2fc");
extern int isWholeStreetSearched __asm__("d_09a5c150");

static inline int isEqual(int first, int second)
{
    return first == second;
}

int CLwtTryBestMatchPlus::findStreet()
{
    enum { MaximumCost = 30, LastEntry = CLwtRankingList<SLwtRankedLocation>::MaximumAmount - 1 };

    char prefix[2];
    int isFound = 0;
    int start = navTime();
    m_totalTicks = isFound;
    if (m_instance && m_ranking && m_nextRanking && m_instance->m_search.m_type == StateIdle && m_instance->m_request.m_columns[ColumnStreet].m_text[0]) {
        lwtTrace(lwtTraceInfo, s_0991f1e4);
        swapRankings();
        m_nextRanking->m_list.clear();
        int first = 0;
        if (!isWholeStreetSearched) {
            switch (m_instance->m_request.m_columns[ColumnStreet].m_text[0]) {
            case '\xc4':
                first = 'A';
                break;
            case '\xd6':
                first = 'O';
                break;
            case '\xdc':
                first = 'U';
                break;
            default:
                first = m_instance->m_request.m_columns[ColumnStreet].m_text[0];
                break;
            }
            prefix[0] = first;
            prefix[1] = 0;
            m_ranking->setStreet(prefix);
            m_nextRanking->setStreet(prefix);
        }
        m_matcher->m_isPrefix = 1;
        int separator = m_matcher->m_separator;
        if ((unsigned)m_pool->getLowestValue(0) >> 6 & 1 && !isList(m_instance->m_request.m_columns[ColumnStreet].m_text))
            m_matcher->m_separator = ',';
        m_matcher->reset();
        int textAmount = m_expander->expand(m_instance->m_request.m_columns[ColumnStreet].m_text);
        for (unsigned i = 0; i < m_expander->getAmount(); i++)
            lwtTrace(lwtTraceInfo, s_0991f210, i, m_expander->getText(i));
        for (int index = 0; index < m_ranking->m_list.getAmount(); index++) {
            if (!m_ranking->goToItem(index, ColumnRefinement, ColumnStreet, 0)) {
                if (!(isEqual(first, 'A') | isEqual(first, 'U')) && first != 'O')
                    continue;
                switch (first) {
                case 'A':
                    first = '\xc4';
                    break;
                case 'U':
                    first = '\xdc';
                    break;
                case 'O':
                    first = '\xd6';
                    break;
                }
                prefix[0] = first;
                prefix[1] = 0;
                m_ranking->setStreet(prefix);
                if (!m_ranking->goToItem(index, ColumnRefinement, ColumnStreet, 0))
                    continue;
            }
            int isUmlaut = 0;
            SLwtRankedLocation location = m_ranking->m_list.getValue(index);
            char street[TextSize];
            unsigned cost = m_ranking->m_list.getCost(index);
            int streetIndex = 0;
            int amount = m_pool->getResultAmount();
            int hasRefinements = 0;
            int hasNextRefinements = 0;
            CISLitSearch *search = m_pool->getSearch();
            CISLitLocation state;
            CISLitLocation nextState;
            if (search) {
                const char *text = search->getFirstText(&hasRefinements, 0, 0, &state, 0, 0);
                copyLitText(street, text, TextSize);
                text = search->getNextText(&hasNextRefinements, 0, 0, &nextState, 0, 0);
                while (streetIndex < amount) {
                    int best = MaximumCost;
                    for (int i = 0; i < textAmount; i++) {
                        int value = m_matcher->getDistance(m_expander->getText(i), street, text, i, MaximumCost) + cost;
                        if (value < best)
                            best = value;
                    }
                    unsigned distance = best;
                    unsigned limit;
                    if (distance >= MaximumCost)
                        limit = 0;
                    else if (m_nextRanking->m_list.getAmount() <= LastEntry)
                        limit = distance + 1;
                    else
                        limit = m_nextRanking->m_list.getCost(LastEntry);
                    if (distance < limit) {
                        if (lwtTraceLevel > 2)
                            lwtTrace(lwtTraceInfo, s_0991f228, streetIndex, distance, street, distance);
                        location.m_state = state;
                        if (!isUmlaut || !m_nextRanking->containsLocation(location, ColumnPostalCode)) {
                            if (hasRefinements) {
                                copyLitText(m_instance->m_search.m_columns[ColumnStreet].m_text, street, TextSize);
                                m_instance->m_search.m_type = ColumnStreetRefinement;
                                if (m_pool->prepare(&m_instance->m_search, 1)) {
                                    int refinements = m_pool->getResultAmount();
                                    if (refinements > 0) {
                                        for (int i = 0; i < refinements; i++) {
                                            location.m_stateCity = i;
                                            if (m_nextRanking->m_list.insert(location, distance))
                                                isFound = 1;
                                        }
                                        if (lwtTraceLevel > 2)
                                            lwtTrace(lwtTraceInfo, s_0991f250, refinements);
                                    }
                                }
                                m_instance->m_search.m_columns[ColumnStreetRefinement].m_text[0] = 0;
                                m_instance->m_search.m_columns[ColumnStreet].m_text[0] = first;
                                m_instance->m_search.m_columns[ColumnStreet].m_text[1] = 0;
                                m_instance->m_search.m_type = ColumnStreet;
                                if (m_pool->prepare(&m_instance->m_search, 1)) {
                                    search = m_pool->getSearch();
                                    search->enter(streetIndex + 1);
                                }
                            } else {
                                location.m_stateCity = -1;
                                if (m_nextRanking->m_list.insert(location, distance))
                                    isFound = 1;
                            }
                        }
                    }
                    copyLitText(street, text, TextSize);
                    hasRefinements = hasNextRefinements;
                    state = nextState;
                    text = search->getNextText(&hasNextRefinements, 0, 0, &nextState, 0, 0);
                    streetIndex++;
                    if (streetIndex == amount && ((isEqual(first, 'A') | isEqual(first, 'U')) || first == 'O')) {
                        isUmlaut = 1;
                        switch (first) {
                        case 'A':
                            first = '\xc4';
                            break;
                        case 'U':
                            first = '\xdc';
                            break;
                        case 'O':
                            first = '\xd6';
                            break;
                        }
                        prefix[0] = first;
                        prefix[1] = 0;
                        location.m_state.reset();
                        m_ranking->setStreet(prefix);
                        if (m_ranking->goToItem(index, ColumnRefinement, ColumnStreet, 0)) {
                            amount = m_pool->getResultAmount();
                            streetIndex = 0;
                            search = m_pool->getSearch();
                            if (search) {
                                text = search->getFirstText(&hasRefinements, 0, 0, &state, 0, 0);
                                copyLitText(street, text, TextSize);
                                text = search->getNextText(&hasNextRefinements, 0, 0, &nextState, 0, 0);
                            }
                        }
                    }
                }
            }
        }
        m_matcher->m_separator = separator;
        if (isFound && m_nextRanking->goToItem(0, ColumnStreet, ColumnStreet, 1)) {
            copyLitText(m_instance->m_result.m_columns[ColumnStreet].m_text, m_instance->m_search.m_columns[ColumnStreet].m_text, TextSize);
            m_instance->m_result.m_type = ColumnStreet;
        }
        m_streetTicks = navTime() - start;
        lwtTrace(lwtTraceInfo, s_0991f270, m_streetTicks * TickMilliseconds);
        m_instance->m_search.m_type = StateIdle;
    } else if (m_instance && m_instance->m_search.m_type != StateIdle) {
        lwtTrace(lwtTraceInfo, s_0991f2ac);
    } else {
        lwtTrace(lwtTraceInfo, s_0991f2fc);
    }
    return isFound;
}
