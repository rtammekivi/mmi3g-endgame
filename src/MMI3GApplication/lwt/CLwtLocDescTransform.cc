/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN17CISLitSearchMatchC1Ev=0x08301d88 _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN10CNavVectorC2Ev=0x0820ec38 _ZN12CLimTextItemC1EPKc=0x08e9d280 _ZN12CLimTextItemC1ERK10CLimNumber=0x0822ceac _ZN10CLimNumberC1Ev=0x08e7cad4 _ZN17CLwtColumnsFillerC1EP13CISLitColumns=0x08f0ec08 _ZN8CLimListC1Ev=0x08ea0e10 _ZN8CLimListD1Ev=0x08203350 _ZN20CLocationTransformerC1Eii=0x08f28a78 memcpy=0x08049910 strcpy=0x08048cd0 sscanf=0x0804b4d8 strstr=0x0804ae2c */
#include "CLwtLocDescTransform.h"
#include "CLwtColumnsFiller.h"
#include "CLwtTextQuery.h"
#include "lwtPosition.h"
#include "lwtTracing.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
char *strcpy(char *target, const char *source);
char *strstr(const char *text, const char *part);
int sscanf(const char *text, const char *format, ...);
}

enum { Unlimited = 0x7fffffff };

int getResultAmount(const CISLitSearchPool *pool) __asm__("FUN_08f0dd74");

extern const char s_aliasMark[] __asm__("s_0991ec44");
extern const char s_aliasFormat[] __asm__("s_0991ec48");
extern const char s_refinementByDistance[] __asm__("s_0991ec50");

struct SNavPoint {
    int m_x;
    int m_y;

    int isValid() const __asm__("FUN_08cc7354");
};

class CNavVector {
public:
    CNavVector();
    SNavPoint *point() __asm__("FUN_0820e334");

private:
    SNavPoint m_point;
};

class CLimPosition : public CNavVector {
public:
    CLimPosition(const int &x, const int &y)
    {
        point()->m_x = x;
        point()->m_y = y;
    }
};

class CLimNumber {
public:
    CLimNumber();
    int append(int value) __asm__("FUN_08e7cc5c");

private:
    int m_0[66];
};

class CLimTextItem {
public:
    CLimTextItem(const char *text);
    CLimTextItem(const CLimNumber &number);

private:
    int m_0[66];
};

class CLimList {
public:
    CLimList();
    ~CLimList();
    int add(const int &kind, const CLimTextItem &text) __asm__("FUN_08ea10fc");
    int add(const int &kind, const CLimPosition &position) __asm__("FUN_08ea135c");
    void clear() __asm__("FUN_0821233c");
    int getCount() const __asm__("FUN_08206160");

private:
    int m_0[519];
};

class CLocationTransformer {
public:
    CLocationTransformer(int language, int isUtf8);
    void transform(const CLimList &criteria, CLimList &location) __asm__("FUN_08f29688");

private:
    int m_0[95];
};

struct SLwtLocDescRequest : SLwtRequest {
    int m_language;
    int m_number;
    SNavPoint m_position;
    int m_32[4];
    char m_city[CISLitColumns::TextSize];
    char m_street[CISLitColumns::TextSize];
};

struct SLwtLocDescReply : SLwtResult {
    CISLitColumns m_columns;
};

int CLwtLocDescTransform::openDatabase()
{
    int isOpen = CLwtJobBase::openDatabase();
    if (isOpen && m_pool && (unsigned)m_pool->getLowestValue(0) >> 28 & 1)
        m_isUtf8 = 1;
    return isOpen;
}

int CLwtLocDescTransform::cutAmbiguity(CISLitColumns *columns, int column)
{
    int isAmbiguous = 0;
    char *text = columns->m_columns[column].m_text;
    if (*text) {
        char *mark = strstr(text, s_aliasMark);
        if (mark) {
            if (mark[2] == '1')
                isAmbiguous = 1;
            *mark = 0;
        }
    }
    return isAmbiguous;
}

void CLwtLocDescTransform::replaceAlias(CISLitColumns *columns)
{
    char *mark = strstr(columns->m_columns[1].m_text, s_aliasMark);
    if (mark) {
        int alias;
        int value;
        sscanf(mark + 2, s_aliasFormat, &alias, &value);
        const char *name = m_pool->openAlias((unsigned short)alias, (short)value, 0);
        if (name)
            copyLitText(columns->m_columns[1].m_text, name, CISLitColumns::TextSize);
        else
            *mark = 0;
    }
    CLwtColumns search;
    copyLitText(search.m_columns[1].m_text, columns->m_columns[1].m_text, CISLitColumns::TextSize);
    search.m_type = 1;
    search.m_number = 0;
    if ((unsigned)m_pool->getLowestValue(0) >> 7 & 1) {
        if (!m_pool->prepare(&search, 1)) {
            search.m_columns[1].m_text[0] = 0;
            copyLitText(search.m_columns[0].m_text, columns->m_columns[1].m_text, CISLitColumns::TextSize);
            search.m_type = 0;
            if (m_pool->prepare(&search, 1)) {
                copyLitText(columns->m_columns[0].m_text, columns->m_columns[1].m_text, CISLitColumns::TextSize);
                columns->m_columns[1].m_text[0] = 0;
            }
        }
    }
}

int CLwtLocDescTransform::isSameName(const char *name, const char *text)
{
    char first;
    char second;
    do {
        second = *text++;
        first = *name++;
    } while ((second != 0 && second == first) != 0);
    return first == 0 & (unsigned char)second < 64;
}

int CLwtLocDescTransform::getMatchState(CISLitColumns *columns, int isStreet)
{
    int state = 0;
    char crossing = columns->m_columns[ColumnCrossing].m_text[0];
    columns->m_columns[ColumnCrossing].m_text[0] = 0;
    columns->m_type = isStreet ? ColumnStreet : ColumnCity;
    if (m_pool->prepare(columns, 1)) {
        CISLitSearchMatch match;
        if (m_pool->findOne(0, 0, 0, &match, 0, 0))
            state = match.m_state;
    }
    columns->m_columns[ColumnCrossing].m_text[0] = crossing;
    return state;
}

int CLwtLocDescTransform::alterStreet(CISLitColumns *columns)
{
    enum { MatchAmount = 5 };

    int result = 0;
    CISLitColumns search = *columns;
    for (int i = ColumnCrossing; i < ColumnAmount; i++)
        search.m_columns[i].m_text[0] = 0;
    search.m_type = ColumnStreet;
    if ((columns->m_columns[1].m_text[0] || search.m_columns[0].m_text[0]) && columns->m_columns[ColumnCity].m_text[0]
        && columns->m_columns[ColumnStreet].m_text[0] && m_pool->prepare(&search, 1)) {
        CISLitSearchMatch matches[MatchAmount];
        int amount = m_pool->getResultAmount();
        int x;
        int y;
        convertCoordinates(LwtFormatSDS, columns->m_areas[2].m_position.m_x, columns->m_areas[2].m_position.m_y, LwtFormatStored, &x, &y);
        for (int i = 0; i < amount; i++) {
            if (i % MatchAmount == 0) {
                copyLitText(search.m_columns[ColumnStreet].m_text, columns->m_columns[ColumnStreet].m_text, CISLitColumns::TextSize);
                search.m_type = ColumnStreet;
                if (!m_pool->prepare(&search, 1) || m_pool->find(i, i + MatchAmount - 1, 0, 0, matches, 0, 0, 0) <= 0)
                    return 0;
            }
            copyLitText(search.m_columns[ColumnStreet].m_text, matches[i % MatchAmount].m_text, CISLitColumns::TextSize);
            search.m_type = ColumnStreet;
            unsigned long long types;
            if (m_pool->prepare(&search, 1) && m_pool->openResult(0, &search, &types, 1, 1) && search.m_areas[2].contains(x, y)) {
                copyLitText(columns->m_columns[ColumnStreet].m_text, search.m_columns[ColumnStreet].m_text, CISLitColumns::TextSize);
                columns->m_columns[ColumnCrossing].m_text[0] = 0;
                columns->m_type = ColumnStreet;
                result = m_pool->prepare(columns, 1);
                break;
            }
        }
    }
    return result;
}

int CLwtLocDescTransform::alterCity(CISLitColumns *columns, int isStreetUsed)
{
    enum { MatchAmount = 10 };

    int result = 0;
    CISLitColumns search = *columns;
    for (int i = ColumnRefinement; i < ColumnAmount; i++)
        search.m_columns[i].m_text[0] = 0;
    search.m_type = ColumnCity;
    if ((columns->m_columns[1].m_text[0] || search.m_columns[0].m_text[0]) && columns->m_columns[ColumnCity].m_text[0]
        && m_pool->prepare(&search, 1)) {
        int nearest = Unlimited;
        int nearestIndex = 0;
        CISLitSearchMatch matches[MatchAmount];
        int amount = m_pool->getResultAmount();
        int x;
        int y;
        convertCoordinates(LwtFormatSDS, columns->m_areas[2].m_position.m_x, columns->m_areas[2].m_position.m_y, LwtFormatStored, &x, &y);
        for (int i = 0; i < amount; i++) {
            if (i % MatchAmount == 0) {
                copyLitText(search.m_columns[ColumnCity].m_text, columns->m_columns[ColumnCity].m_text, CISLitColumns::TextSize);
                search.m_columns[ColumnStreet].m_text[0] = 0;
                search.m_type = ColumnCity;
                if (!m_pool->prepare(&search, 1) || m_pool->find(i, i + MatchAmount - 1, 0, 0, matches, 0, 0, 0) <= 0)
                    return 0;
            }
            copyLitText(search.m_columns[ColumnCity].m_text, matches[i % MatchAmount].m_text, CISLitColumns::TextSize);
            copyLitText(search.m_columns[ColumnStreet].m_text, columns->m_columns[ColumnStreet].m_text, CISLitColumns::TextSize);
            search.m_type = ColumnStreet;
            unsigned long long types;
            if (isStreetUsed && search.m_columns[ColumnStreet].m_text[0] && m_pool->prepare(&search, 1)) {
                search.m_type = ColumnCity;
                search.m_columns[ColumnStreet].m_text[0] = 0;
                if (m_pool->prepare(&search, 1) && m_pool->openResult(0, &search, &types, 1, 1) && search.m_areas[1].contains(x, y)) {
                    copyLitText(columns->m_columns[ColumnCity].m_text, search.m_columns[ColumnCity].m_text, CISLitColumns::TextSize);
                    columns->m_columns[ColumnRefinement].m_text[0] = 0;
                    result = 1;
                    break;
                }
            } else {
                search.m_columns[ColumnStreet].m_text[0] = 0;
                search.m_type = ColumnCity;
                if (m_pool->prepare(&search, 1) && m_pool->openResult(0, &search, &types, 1, 1)) {
                    int distance = ((const CISLitRectangle *)&search.m_areas[1])->getDistance(x, y);
                    if (distance < nearest) {
                        nearest = distance;
                        nearestIndex = i;
                    }
                }
            }
        }
        if (!result) {
            if (nearest != Unlimited) {
                copyLitText(search.m_columns[ColumnCity].m_text, columns->m_columns[ColumnCity].m_text, CISLitColumns::TextSize);
                search.m_type = ColumnCity;
                if (m_pool->prepare(&search, 1)) {
                    m_pool->find(nearestIndex, nearestIndex + 1, 0, 0, matches, 0, 0, 0);
                    copyLitText(columns->m_columns[ColumnCity].m_text, matches[0].m_text, CISLitColumns::TextSize);
                    columns->m_columns[ColumnRefinement].m_text[0] = 0;
                    result = 1;
                }
            }
        }
    }
    return result;
}

int CLwtLocDescTransform::alterCrossing(CISLitColumns *columns)
{
    enum { MatchAmount = 10 };

    int result = 1;
    if ((columns->m_columns[1].m_text[0] || columns->m_columns[0].m_text[0]) && columns->m_columns[ColumnCity].m_text[0]
        && columns->m_columns[ColumnStreet].m_text[0] && getMatchState(columns, 1)) {
        char saved[ColumnAmount - ColumnCrossing];
        result = 0;
        for (int i = ColumnCrossing; i < ColumnAmount; i++) {
            saved[i - ColumnCrossing] = columns->m_columns[i].m_text[0];
            columns->m_columns[i].m_text[0] = 0;
        }
        columns->m_type = ColumnCrossing;
        if (m_pool->prepare(columns, 1)) {
            int amount;
            int index = 0;
            int found;
            CISLitSearchMatch matches[MatchAmount];
            amount = getResultAmount(m_pool);
            while (amount > index & !result) {
                found = m_pool->find(index, index + MatchAmount - 1, 0, 0, matches, 0, 0, 0);
                index += found;
                columns->m_columns[ColumnCrossing].m_text[0] = saved[0];
                for (int i = 0; i < found; i++) {
                    if (isSameName(columns->m_columns[ColumnCrossing].m_text, matches[i].m_text)) {
                        strcpy(columns->m_columns[ColumnCrossing].m_text, matches[i].m_text);
                        result = 1;
                        break;
                    }
                }
            }
            if (!result) {
                int x;
                int y;
                convertCoordinates(LwtFormatSDS, columns->m_areas[2].m_position.m_x, columns->m_areas[2].m_position.m_y, LwtFormatStored, &x, &y);
                index = 0;
                int nearest = Unlimited;
                int nearestIndex = 0;
                columns->m_columns[ColumnCrossing].m_text[0] = 0;
                while (!result & amount > index) {
                    found = m_pool->find(index, index + MatchAmount - 1, 0, 0, matches, 0, 0, 0);
                    index += found;
                    for (int i = 0; i < found; i++) {
                        CISLitColumns search = *columns;
                        strcpy(search.m_columns[ColumnCrossing].m_text, matches[i].m_text);
                        unsigned long long types;
                        if (m_pool->prepare(&search, 1) && m_pool->openResult(0, &search, &types, 1, 1)) {
                            int distance = ((const CISLitRectangle *)&search.m_areas[2])->getDistance(x, y);
                            if (distance == 0) {
                                strcpy(columns->m_columns[ColumnCrossing].m_text, matches[i].m_text);
                                result = 1;
                                break;
                            }
                            if (distance < nearest) {
                                nearest = distance;
                                nearestIndex = index + i - found;
                            }
                        }
                    }
                    if (!m_pool->prepare(columns, 1))
                        break;
                }
                if (!result) {
                    m_pool->find(nearestIndex, nearestIndex + 1, 0, 0, matches, 0, 0, 0);
                    strcpy(columns->m_columns[ColumnCrossing].m_text, matches[0].m_text);
                    result = 1;
                }
            }
        }
        for (int i = ColumnCrossing + 1; i < ColumnAmount; i++)
            columns->m_columns[i].m_text[0] = saved[i - ColumnCrossing];
    } else {
        columns->m_columns[ColumnCrossing].m_text[0] = 0;
    }
    return result;
}

int CLwtLocDescTransform::alterCityRefinement(CISLitColumns *columns)
{
    enum { MatchAmount = 10 };

    int result = 1;
    if ((columns->m_columns[1].m_text[0] || columns->m_columns[0].m_text[0]) && getMatchState(columns, 0)) {
        result = 0;
        int x;
        int y;
        convertCoordinates(LwtFormatSDS, columns->m_areas[2].m_position.m_x, columns->m_areas[2].m_position.m_y, LwtFormatStored, &x, &y);
        char refinement[CISLitColumns::TextSize];
        copyLitText(refinement, columns->m_columns[ColumnRefinement].m_text, CISLitColumns::TextSize);
        char saved[ColumnAmount - ColumnRefinement - 1];
        columns->m_columns[ColumnRefinement].m_text[0] = 0;
        for (int i = ColumnRefinement + 1; i < ColumnAmount; i++) {
            saved[i - ColumnRefinement - 1] = columns->m_columns[i].m_text[0];
            columns->m_columns[i].m_text[0] = 0;
        }
        columns->m_type = ColumnRefinement;
        if (m_pool->prepare(columns, 1)) {
            char nearestText[CISLitColumns::TextSize];
            CISLitSearchMatch matches[MatchAmount];
            int amount = getResultAmount(m_pool);
            int nearest = Unlimited;
            int i = 0;
            nearestText[0] = 0;
            CISLitArea area = columns->m_areas[2];
            for (; amount > i; i++) {
                int match = i % MatchAmount;
                if (match == 0) {
                    columns->m_columns[ColumnRefinement].m_text[0] = 0;
                    if (!m_pool->prepare(columns, 1))
                        break;
                    m_pool->find(i, i + MatchAmount - 1, 0, 0, matches, 0, 0, 0);
                }
                columns->m_type = ColumnRefinement;
                copyLitText(columns->m_columns[ColumnRefinement].m_text, matches[match].m_text, CISLitColumns::TextSize);
                if (isSameName(columns->m_columns[ColumnRefinement].m_text, refinement)) {
                    result = 1;
                    break;
                }
                unsigned long long types;
                if (m_pool->prepare(columns, 1) && m_pool->openResult(0, columns, &types, 1, 1)) {
                    const CISLitRectangle *rectangle = (const CISLitRectangle *)columns->getArea(ColumnAmount);
                    if (rectangle) {
                        int distance = rectangle->getDistance(x, y);
                        if (distance < nearest) {
                            nearest = distance;
                            copyLitText(nearestText, columns->m_columns[ColumnRefinement].m_text, CISLitColumns::TextSize);
                        }
                    }
                }
            }
            if (!result & nearest != Unlimited) {
                lwtTrace(lwtTraceInfo, s_refinementByDistance, nearest);
                copyLitText(columns->m_columns[ColumnRefinement].m_text, nearestText, CISLitColumns::TextSize);
                result = 1;
            }
            columns->m_areas[2] = area;
        }
        for (int i = ColumnRefinement + 1; i < ColumnAmount; i++)
            columns->m_columns[i].m_text[0] = saved[i - ColumnRefinement - 1];
    } else {
        columns->m_columns[ColumnRefinement].m_text[0] = 0;
    }
    return result;
}

int CLwtLocDescTransform::handleRequest(CNavDataQueue *queue)
{
    enum { CriterionStreet = 3, CriterionCity = 121, CriterionNumber = 123, CriterionPosition = 124 };
    enum { StateDone = 34, StateFailed = 36 };

    int result = 0;
    SLwtLocDescRequest *request = (SLwtLocDescRequest *)getNextRequest(queue);
    SLwtLocDescReply *reply = (SLwtLocDescReply *)getResultMessage(request, sizeof(SLwtLocDescReply), 1);
    if (reply) {
        int isFound = 0;
        CISLitColumns *columns = &reply->m_columns;
        columns->reset();
        if (m_pool) {
            CLimList criteria;
            CLimList location;
            CLocationTransformer transformer(request->m_language, m_isUtf8);
            if (request->m_position.isValid())
                criteria.add(CriterionPosition, CLimPosition(request->m_position.m_x, request->m_position.m_y));
            if (request->m_city[0])
                criteria.add(CriterionCity, CLimTextItem(request->m_city));
            if (request->m_street[0])
                criteria.add(CriterionStreet, CLimTextItem(request->m_street));
            if (request->m_number) {
                CLimNumber number;
                number.append(request->m_number);
                criteria.add(CriterionNumber, CLimTextItem(number));
            }
            location.clear();
            transformer.transform(criteria, location);
            if (location.getCount() > 0) {
                CLwtColumnsFiller filler(columns);
                reply->m_columns.m_type = filler.fillAll(location);
                reply->m_columns.m_number = request->m_language;
                replaceAlias(columns);
                int isAmbiguous = cutAmbiguity(columns, ColumnStreet);
                if (reply->m_columns.m_columns[ColumnCity].m_text[0]) {
                    if ((unsigned)m_pool->getLowestValue(0) >> 5 & 1)
                        isFound = alterCity(columns, isAmbiguous);
                    else
                        isFound = alterCityRefinement(columns);
                } else {
                    isFound = 1;
                }
                if ((unsigned)m_pool->getLowestValue(0) >> 6 & 1) {
                    if (isAmbiguous)
                        alterStreet(columns);
                } else {
                    alterCrossing(columns);
                }
            }
        }
        reply->m_columns.m_type = isFound ? StateDone : StateFailed;
        releaseResultMessage(request, sizeof(SLwtLocDescReply));
        result = 1;
    }
    return result;
}
