/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-implicit-templates -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN14SLwtNameResultC1Ev=0x08301d88 _ZN15CLwtRankingListIiEC1Ev=0x08f12ce8 _ZNK15CLwtRankingListIiE9getAmountEv=0x08f103e6 _ZNK15CLwtRankingListIiE8getValueEi=0x08f12c54 _ZNK15CLwtRankingListIiE7getCostEi=0x08f12c94 _ZN15CLwtRankingListIiE6insertERKiRKj=0x08f10330 _ZN13CLwtTextQueryC1EPKciPv=0x08cce034 _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c */
#include "CLwtLitAccess.h"
#include "CLwtTextQuery.h"
#include "CLwtTryBestMatchPlus.h"
#include "lwtTracing.h"

enum { StateIdle = 34, StateFailed = 36, TickMilliseconds = 10 };

int navTime() __asm__("FUN_08e882c4");
int currentLanguage() __asm__("FUN_08edb268");

extern int lwtTraceLevel __asm__("d_09a5c158");
extern const char s_0991ed08[] __asm__("s_0991ed08");
extern const char s_0991ed20[] __asm__("s_0991ed20");
extern const char s_0991ed54[] __asm__("s_0991ed54");
extern const char s_0991ed88[] __asm__("s_0991ed88");
extern const char s_0991f428[] __asm__("s_0991f428");
extern const char s_0991f450[] __asm__("s_0991f450");
extern const char s_0991f460[] __asm__("s_0991f460");
extern const char s_0991f498[] __asm__("s_0991f498");
extern const char s_0991f4c4[] __asm__("s_0991f4c4");
extern const char s_0991f4f4[] __asm__("s_0991f4f4");
extern const char s_0991f530[] __asm__("s_0991f530");

static inline int isNull(const void *pointer)
{
    return pointer == 0;
}

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

static inline int isLess(int value, int limit)
{
    return value < limit;
}

int CLwtTryBestMatchPlus::fillRankingListCountries(CLwtRankingList<int> &ranking, const char *name, unsigned maximum)
{
    enum { FieldAmount = 4, FieldDialCode = 3, DialCodeSize = 10, ScanLimit = 0xffff, DistanceLimit = 255 };

    if (isNull(m_instance) | isNull(name) || !*name)
        return 0;
    int language = m_instance->m_search.m_number;
    m_instance->m_search.m_number = currentLanguage();
    int amount = getLwtLitAccess()->search(&m_instance->m_search, 1) ? m_pool->getResultAmount() : 0;
    int nameAmount = 0;
    m_matcher->reset();
    if (amount > 0) {
        SLwtNameResult results[1];
        CLwtTextQuery query(s_0991ed08, CLwtTextQuery::LanguageSchema, reinterpret_cast<void *>(m_4));
        char *fields[FieldAmount];
        for (int index = 0; index < amount; index++) {
            if (getLwtLitAccess()->find(index, index, 0, 0, results, 0, &query, 0) == 1) {
                int fieldAmount = 0;
                char *text = results[0].m_name;
                while (fieldAmount < FieldAmount && *text) {
                    if (*text == '|') {
                        *text = 0;
                        fields[fieldAmount++] = text + 1;
                    }
                    text++;
                }
                while (*text)
                    text++;
                if (fieldAmount == FieldAmount) {
                    if (!compareLitText(fields[0], name) || !compareLitText(fields[1], name) || !compareLitText(fields[2], name)) {
                        lwtTrace(lwtTraceInfo, s_0991ed20, results);
                        ranking.insert(index, 0);
                    } else {
                        int size = text - fields[FieldDialCode];
                        if (!compareLitText(fields[FieldDialCode], name, size)) {
                            lwtTrace(lwtTraceInfo, s_0991ed54, results);
                            ranking.insert(index, size > DialCodeSize ? 0 : DialCodeSize - size);
                        }
                    }
                }
            }
        }
    }
    m_instance->m_search.m_number = 0;
    if (ranking.getAmount() <= 0 && *name != '+') {
        nameAmount = getLwtLitAccess()->search(&m_instance->m_search, 1) ? m_pool->getResultAmount() : 0;
        if (nameAmount > 0) {
            CISLitSearch *search = m_pool->getSearch();
            if (search) {
                {
                    unsigned insertionCost = m_matcher->m_insertionCost;
                    m_matcher->m_insertionCost = ScanLimit;
                    const char *text = search->getFirstText(0, 0, 0, 0, 0, 0);
                    int index = 0;
                    while (isSet(text) & isLess(index, nameAmount)) {
                        unsigned distance = m_matcher->getDistance(name, text, 0, 0, DistanceLimit);
                        bool isInserted = distance <= maximum && ranking.insert(index, distance);
                        if (lwtTraceLevel > 3 || (lwtTraceLevel > 2 && isInserted))
                            lwtTrace(lwtTraceInfo, s_0991ed88, index, distance, isInserted ? '!' : '-', text);
                        text = search->getNextText(0, 0, 0, 0, 0, 0);
                        index++;
                    }
                    m_matcher->m_insertionCost = insertionCost;
                }
            }
        }
    }
    m_instance->m_search.m_number = language;
    return amount + nameAmount;
}

int CLwtTryBestMatchPlus::findCountry()
{
    int isFound = 0;
    int start = navTime();
    if (m_instance && m_ranking && m_nextRanking && m_instance->m_search.m_type == StateIdle) {
        lwtTrace(lwtTraceInfo, s_0991f428);
        CLwtRankingList<int> ranking;
        SLwtNameResult result;
        int inserted = 0;
        int amount = 0;
        m_instance->m_search.m_columns[ColumnCountry].m_text[0] = 0;
        if (m_instance->m_request.m_columns[ColumnCountry].m_text[0]) {
            m_instance->m_search.m_type = ColumnCountry;
            inserted = fillRankingListCountries(ranking, m_instance->m_request.m_columns[ColumnCountry].m_text, 0xffff);
            amount = ranking.getAmount();
            if (amount == 1 || ranking.getCost(0) < ranking.getCost(1)) {
                if (getLwtLitAccess()->getText(ranking.getValue(0), 0, 0, &result, 0, 0)) {
                    copyLitText(m_instance->m_search.m_columns[ColumnCountry].m_text, result.m_name, TextSize);
                    isFound = 1;
                }
            }
        }
        if (lwtTraceLevel > 1) {
            for (int i = 0; i < amount; i++) {
                if (getLwtLitAccess()->getText(ranking.getValue(i), 0, 0, &result, 0, 0))
                    lwtTrace(lwtTraceInfo, s_0991f450, i, ranking.getCost(i), result.m_name);
            }
        }
        if (isFound) {
            copyLitText(m_instance->m_result.m_columns[ColumnCountry].m_text, m_instance->m_search.m_columns[ColumnCountry].m_text, TextSize);
            m_instance->m_result.m_type = ColumnCountry;
            lwtTrace(lwtTraceInfo, s_0991f460, amount, inserted, ranking.getCost(0), m_instance->m_search.m_columns[ColumnCountry].m_text);
        } else {
            lwtTrace(lwtTraceInfo, s_0991f498);
        }
        lwtTrace(lwtTraceInfo, s_0991f4c4);
        m_instance->m_search.m_type = isFound ? StateIdle : StateFailed;
        m_countryTicks = navTime() - start;
        lwtTrace(lwtTraceInfo, s_0991f4f4, m_countryTicks * TickMilliseconds);
    } else {
        lwtTrace(lwtTraceInfo, s_0991f530);
    }
    return isFound;
}
