/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-implicit-templates -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN18CLwtTBMRankingListC1Ev=0x08f14328 _ZN19CLevenshteinMatcherC1Ecciiiiiiii=0x09385a38 _ZN19CLevenshteinMatcherD1Ev=0x09385ab8 _ZN14SLwtNameResultC1Ev=0x08301d88 _ZN13CLwtTextQueryC1EPKciPv=0x08cce034 _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c _ZN15CLwtRankingListI18SLwtRankedLocationE5clearEv=0x08f10d7a _ZNK15CLwtRankingListI18SLwtRankedLocationE9getAmountEv=0x08f1081c _ZNK15CLwtRankingListI18SLwtRankedLocationE7getCostEi=0x08f11838 _ZNK15CLwtRankingListI18SLwtRankedLocationE8getValueEi=0x08f11c90 memcpy=0x08049910 */
#include "CLwtLitAccess.h"
#include "CLwtTextQuery.h"
#include "CLwtTryBestMatchPlus.h"
#include "lwtTracing.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

enum { StateIdle = 34, NoColumn = 36 };

extern int lwtTraceLevel __asm__("d_09a5c158");
extern const char s_0991f584[] __asm__("s_0991f584");
extern const char s_0991f5ac[] __asm__("s_0991f5ac");
extern const char s_0991f5b4[] __asm__("s_0991f5b4");
extern const char s_0991f5f8[] __asm__("s_0991f5f8");
extern const char s_0991f654[] __asm__("s_0991f654");
extern const char s_0991f6bc[] __asm__("s_0991f6bc");
extern const char s_0991f6e0[] __asm__("s_0991f6e0");

static inline int isDifferent(int first, int second)
{
    return first != second;
}

void CLwtTryBestMatchPlus::createRanking()
{
    enum { CodeSize = 7 };

    lwtTrace(lwtTraceInfo, s_0991f584);
    if (m_instance) {
        CLwtTBMRankingList ranking;
        m_ranking = &m_instance->m_ranking;
        m_nextRanking = &ranking;
        m_ranking->initialize(m_pool, getLwtLitAccess()->getIterator(), &m_instance->m_search, &m_instance->m_request);
        m_nextRanking->initialize(m_pool, getLwtLitAccess()->getIterator(), &m_instance->m_search, &m_instance->m_request);
        CLevenshteinMatcher matcher(getLwtLitAccess()->getSeparator(), ',', 2, 1, m_isUtf8Database, 3, 3, 2, 1, 0);
        m_matcher = &matcher;
        m_instance->m_ranking.m_list.clear();
        m_instance->m_search.m_type = StateIdle;
        findCountry();
        if (m_abbreviations) {
            char country[CodeSize];
            country[0] = 0;
            int isMore = 0;
            SLwtNameResult result;
            CLwtTextQuery query(s_0991f5ac, CLwtTextQuery::LanguageSchema, reinterpret_cast<void *>(m_4));
            int language = m_instance->m_search.m_number;
            m_instance->m_search.m_type = ColumnCountry;
            m_instance->m_search.m_number = 0;
            if (getLwtLitAccess()->search(&m_instance->m_search, 1)) {
                if (getLwtLitAccess()->find(0, 0, 0, 0, &result, &isMore, &query, 0)) {
                    const char *text = result.m_name;
                    while (isDifferent(*text, 0) & isDifferent(*text, '|'))
                        text++;
                    text++;
                    if (isDifferent(*text, 0) & isDifferent(*text, ' ')) {
                        unsigned size = 0;
                        while (size < CodeSize - 1 && *text && *text != ' ' && *text != ';')
                            country[size++] = *text++;
                        country[size] = 0;
                    }
                }
            }
            lwtTrace(lwtTraceInfo, s_0991f5b4, country);
            int error = m_abbreviations->load(country);
            if (!error) {
                if (!m_expander->setAbbreviations(m_abbreviations)) {
                    lwtTrace(lwtTraceInfo, s_0991f5f8);
                    m_expander->clear();
                }
            } else {
                m_expander->clear();
                m_expander->disable();
                lwtTrace(lwtTraceInfo, s_0991f654, country, error);
            }
            m_instance->m_search.m_number = language;
        }
        m_instance->m_search.m_type = StateIdle;
        findPostalCode();
        findCity();
        findStreet();
        if (&m_instance->m_ranking != m_nextRanking)
            m_instance->m_ranking = *m_nextRanking;
        memcpy(m_nextRanking->getTexts(), m_ranking->getTexts(), m_nextRanking->getTextSize());
        if (lwtTraceLevel > 1) {
            for (int index = 0; index < m_instance->m_ranking.m_list.getAmount(); index++) {
                int column = NoColumn;
                SLwtRankedLocation location = m_instance->m_ranking.m_list.getValue(index);
                if (location.m_city >= 0)
                    column = ColumnCity;
                if (location.m_postalCode >= 0)
                    column = ColumnPostalCode;
                if (location.m_street >= 0)
                    column = ColumnRefinement;
                if (location.m_state.m_block >= 0)
                    column = ColumnStreet;
                if (location.m_stateCity >= 0)
                    column = ColumnStreetRefinement;
                m_instance->m_search.m_columns[ColumnCity].m_text[0] = 0;
                m_instance->m_search.m_columns[ColumnPostalCode].m_text[0] = 0;
                m_instance->m_search.m_columns[ColumnRefinement].m_text[0] = 0;
                m_instance->m_search.m_columns[ColumnStreet].m_text[0] = 0;
                m_instance->m_search.m_columns[ColumnStreetRefinement].m_text[0] = 0;
                if (m_instance->m_ranking.goToItem(index, column, column, 1))
                    lwtTrace(lwtTraceInfo, s_0991f6bc, m_instance->m_ranking.m_list.getCost(index),
                             m_instance->m_search.m_columns[ColumnCountry].m_text, m_instance->m_search.m_columns[ColumnCity].m_text,
                             m_instance->m_search.m_columns[ColumnPostalCode].m_text, m_instance->m_search.m_columns[ColumnRefinement].m_text,
                             m_instance->m_search.m_columns[ColumnStreet].m_text, m_instance->m_search.m_columns[ColumnStreetRefinement].m_text);
            }
        }
    } else {
        lwtTrace(lwtTraceInfo, s_0991f6e0);
    }
}
