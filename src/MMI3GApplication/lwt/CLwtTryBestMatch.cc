/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN14SLwtNameResultC1Ev=0x08301d88 memcpy=0x08049910 */
#include "CLwtCountryDetails.h"
#include "CLwtNameList.h"
#include "CLwtTextQuery.h"
#include "CLwtTryBestMatch.h"
#include "lwtTracing.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

extern const char noReply[] __asm__("s_0991f94c");
extern const char noCountry[] __asm__("s_0991f994");
extern const char noMixer[] __asm__("s_0991f9d4");

struct SLwtBestMatchRequest {
    int m_values[5];
    CLwtColumns m_columns;
};

struct SLwtBestMatchReply {
    enum { Type = 9, CountrySize = 120 };

    int m_values[3];
    char m_country[CountrySize];
    int m_results[CLwtTryBestMatch::ColumnAmount];
    CISLitArea m_area;
};

void *createLwtReply(CNavDataQueue *queue, int size, int type) __asm__("FUN_08f07c6c");
int getNextCharacters(CISLitSearchPool *pool, const CISLitColumns *columns, int mode, unsigned short *characters, int amount, int isUnique) __asm__("FUN_08ccbbe8");
int openLitColumns(CISLitSearchPool *pool, int first, const CISLitColumns *columns, unsigned long long *types, int mode, void *context) __asm__("FUN_08ccc814");

static inline int isDifferent(int first, int second)
{
    return first != second;
}

void CLwtTryBestMatch::init()
{
    if (m_request && m_results) {
        for (unsigned short i = 0; i < ColumnAmount; i++)
            m_results[i] = Unused;
        m_isCityUsed = m_request->m_columns[City].m_text[0] || m_request->m_columns[AreaCity].m_text[0];
        m_isPostalUsed = m_request->m_columns[PostalCode].m_text[0] || m_request->m_columns[AreaPostalCode].m_text[0];
        m_isStateUsed = m_request->m_columns[State].m_text[0] != 0;
        m_isDistrictUsed = m_request->m_columns[StateDistrict].m_text[0] != 0;
        m_isNumberUsed = m_request->m_columns[AreaNumber].m_text[0] != 0;
        m_hasCity = m_request->m_columns[City].m_text[0] || m_request->m_columns[PostalCode].m_text[0];
        m_isStateStreetUsed = 0;
        m_isStateCityUsed = 0;
        m_isStreetUsed = 0;
    }
}

int CLwtTryBestMatch::isUnique(int isSeparatorAllowed)
{
    unsigned short characters[256];
    short amount = getNextCharacters(m_pool, m_columns, 0, characters, 256, 1);
    int isUnique = 0;
    if (!characters[0] || (isSeparatorAllowed ? amount == 1 && characters[0] == '/' : 0))
        isUnique = 1;
    return isUnique;
}

int CLwtTryBestMatch::matchState(int cityColumn)
{
    int result = Matched;
    if (m_isStateUsed) {
        result = NotFound;
        if (search(State)) {
            if (isUnique(0)) {
                SLwtNameResult found;
                if (m_pool->findOne(0, 0, 0, (CISLitSearchMatch *)&found, 0, 0)) {
                    if (found.m_376[0])
                        result = m_isStateCityUsed || m_isStateStreetUsed ? Matched : Incomplete;
                    else
                        result = Matched;
                }
            } else {
                result = Ambiguous;
            }
        }
        setResult(State, result);
        if (isDifferent(result, Ambiguous) & isDifferent(result, NotFound) && m_isStateCityUsed)
            result = check(cityColumn);
    }
    return result == Matched || (result == Incomplete && !m_hasCity);
}

int CLwtTryBestMatch::matchCity(int cityColumn, int postalColumn, int streetColumn)
{
    int result = Matched;
    if (m_isCityUsed)
        result = check(cityColumn);
    if (result == Matched && m_isPostalUsed) {
        result = NotFound;
        if (search(postalColumn)) {
            if (isUnique(0)) {
                SLwtNameResult found;
                if (m_pool->findOne(0, 0, 0, (CISLitSearchMatch *)&found, 0, 0)) {
                    if (found.m_376[0] && !m_isStreetUsed)
                        result = Incomplete;
                    else
                        result = Matched;
                }
            } else {
                result = Ambiguous;
            }
        } else if (m_isCityUsed) {
            m_columns->m_columns[cityColumn].m_text[0] = 0;
            m_columns->m_type = postalColumn;
            if (m_pool->prepare(m_columns, 1)) {
                setResult(cityColumn, Replaced);
                result = Replaced;
            }
        }
        setResult(postalColumn, result);
        if (result == Matched && m_isStreetUsed) {
            if (search(streetColumn)) {
                result = Matched;
                if (!isUnique(0))
                    result = Ambiguous;
            } else {
                result = NotFound;
            }
            setResult(streetColumn, result);
        }
    }
    return result == Matched;
}

int CLwtTryBestMatch::tryBestMatch(SLwtBestMatchRequest *request)
{
    SLwtBestMatchReply *reply = (SLwtBestMatchReply *)createLwtReply(m_queue, sizeof *reply, SLwtBestMatchReply::Type);
    if (!reply) {
        lwtTrace(lwtTraceInfo, noReply);
        return 0;
    }
    m_results = reply->m_results;
    m_request = &request->m_columns;
    init();
    if (m_pool) {
        CLwtColumns columns;
        m_columns = &columns;
        columns.m_number = 0;
        int result;
        if (m_countries->findCountryName(request->m_columns.m_columns[Country].m_text, reply->m_country, sizeof reply->m_country, request->m_columns.m_number)) {
            result = Matched;
            copyLitText(m_columns->m_columns[Country].m_text, reply->m_country, CISLitColumns::TextSize);
        } else {
            result = NotFound;
        }
        setResult(Country, result);
        if (result == Matched) {
            if (m_hasCity) {
                m_isStreetUsed = m_request->m_columns[Street].m_text[0] != 0;
                m_isStateStreetUsed = m_request->m_columns[StateStreet].m_text[0] != 0;
                m_isStateCityUsed = m_request->m_columns[StateCity].m_text[0] != 0;
                if (matchCity(City, PostalCode, Street) && matchState(StateCity)
                    && (!m_isDistrictUsed || (matchColumn(StateDistrict) && (!m_isStateStreetUsed || check(StateStreet) == Matched)))) {
                    memcpy(&columns, m_request, sizeof columns);
                    if (m_pool->prepare(&columns, 1)) {
                        unsigned long long types;
                        if (openLitColumns(m_pool, 0, &columns, &types, 1, (void *)1)) {
                            const CISLitArea *area = columns.getArea(Position);
                            if (area)
                                memcpy(&reply->m_area, area, sizeof reply->m_area);
                        }
                    }
                }
            } else {
                m_isStreetUsed = m_request->m_columns[AreaStreet].m_text[0] != 0;
                if (matchState(StateCity) && (!m_isDistrictUsed || matchColumn(StateDistrict)) && matchCity(AreaCity, AreaPostalCode, AreaStreet) && m_isNumberUsed)
                    matchColumn(AreaNumber);
            }
        } else {
            lwtTrace(lwtTraceInfo, noCountry);
        }
    } else {
        lwtTrace(lwtTraceInfo, noMixer);
    }
    return sizeof *reply;
}
