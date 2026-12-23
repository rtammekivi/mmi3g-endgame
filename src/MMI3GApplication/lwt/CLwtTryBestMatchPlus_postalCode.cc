/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-implicit-templates -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN14SLwtNameResultC1Ev=0x08301d88 _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN15CLwtRankingListI18SLwtRankedLocationE6insertERKS0_RKj=0x08f10848 strlen=0x0804cc08 memcpy=0x08049910 */
#include "CLwtLitAccess.h"
#include "CLwtTryBestMatchPlus.h"
#include "lwtTracing.h"

extern "C" unsigned strlen(const char *text);

enum { StateIdle = 34, TickMilliseconds = 10 };

int navTime() __asm__("FUN_08e882c4");

extern int lwtTraceLevel __asm__("d_09a5c158");
extern const char s_0991ed98[] __asm__("s_0991ed98");
extern const char s_0991edc8[] __asm__("s_0991edc8");
extern const char s_0991edf8[] __asm__("s_0991edf8");
extern const char s_0991ee38[] __asm__("s_0991ee38");
extern const char s_0991ee64[] __asm__("s_0991ee64");
extern const char s_0991eea4[] __asm__("s_0991eea4");

int CLwtTryBestMatchPlus::findPostalCode()
{
    enum { CharacterAmount = 256, MaximumResults = 39 };

    int isFound = 0;
    int start = navTime();
    if (m_instance && m_ranking && m_nextRanking && m_instance->m_search.m_type == StateIdle) {
        lwtTrace(lwtTraceInfo, s_0991ed98);
        swapRankings();
        if (copyLitText(m_instance->m_search.m_columns[ColumnCity].m_text, m_instance->m_request.m_columns[ColumnCity].m_text, TextSize)) {
            m_instance->m_search.m_type = ColumnCity;
            int hasMore = 0;
            int isUsable = 0;
            int amount = 0;
            bool hasMatch = false;
            if (getLwtLitAccess()->search(&m_instance->m_search, 1)) {
                hasMatch = 1;
                unsigned short characters[CharacterAmount];
                characters[0] = isFound;
                if (getLwtLitAccess()->getNextCharacters(&m_instance->m_search, 0, characters, CharacterAmount, 1) > 0 && characters[0])
                    hasMore = true;
                amount = m_pool->getResultAmount();
                if (amount >= 1 && amount <= MaximumResults)
                    isUsable = 1;
            }
            if (!hasMatch || hasMore) {
                char text[TextSize];
                copyLitText(text, m_instance->m_search.m_columns[ColumnCity].m_text, TextSize);
                int size = strlen(text);
                if (size < TextSize - 1) {
                    for (; size >= 0; size--)
                        m_instance->m_search.m_columns[ColumnCity].m_text[size + 1] = m_instance->m_search.m_columns[ColumnCity].m_text[size];
                    m_instance->m_search.m_columns[ColumnCity].m_text[0] = '0';
                    if (getLwtLitAccess()->search(&m_instance->m_search, 1))
                        isUsable = 1;
                    else
                        copyLitText(m_instance->m_search.m_columns[ColumnCity].m_text, text, TextSize);
                }
            }
            if (isUsable) {
                lwtTrace(lwtTraceInfo, s_0991edc8);
                m_nextRanking->setCity(m_instance->m_search.m_columns[ColumnCity].m_text);
                m_ranking->setCity(m_instance->m_search.m_columns[ColumnCity].m_text);
                int size = strlen(m_instance->m_search.m_columns[ColumnCity].m_text);
                SLwtNameResult results[PageSize];
                for (int index = 0; index < amount; index++) {
                    int row = index % PageSize;
                    if (row == 0)
                        getLwtLitAccess()->find(index, index + PageSize - 1, 0, 0, results, 0, 0, 0);
                    SLwtRankedLocation location;
                    unsigned cost = strlen(results[row].m_name) - size;
                    location.m_city = index;
                    location.m_postalCode = location.m_street = location.m_stateCity = -1;
                    location.m_state.reset();
                    int isInserted = m_nextRanking->m_list.insert(location, cost);
                    if (lwtTraceLevel > 2)
                        lwtTrace(lwtTraceInfo, s_0991edf8,
                                 m_instance->m_request.m_columns[ColumnCity].m_text, results[row].m_name, location.m_city, cost);
                    if (isInserted)
                        isFound = 1;
                }
            } else {
                m_instance->m_search.m_columns[ColumnCity].m_text[0] = 0;
                lwtTrace(lwtTraceInfo, s_0991ee38);
            }
            if (isFound && m_instance->m_ranking.goToItem(0, ColumnCity, ColumnCity, 1)) {
                copyLitText(m_instance->m_result.m_columns[ColumnCity].m_text, m_instance->m_search.m_columns[ColumnCity].m_text, TextSize);
                m_instance->m_result.m_type = ColumnCity;
            }
        }
        m_postalTicks = navTime() - start;
        lwtTrace(lwtTraceInfo, s_0991ee64, m_postalTicks * TickMilliseconds);
        m_instance->m_search.m_type = StateIdle;
    } else {
        lwtTrace(lwtTraceInfo, s_0991eea4);
    }
    return isFound;
}
