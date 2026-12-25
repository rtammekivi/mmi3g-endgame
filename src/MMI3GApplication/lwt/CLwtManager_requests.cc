/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN12CLwtNameListC1Ev=0x08f1f4cc _ZN12CLwtNameListD1Ev=0x08f1f56c _ZN14SLwtNameResultC1Ev=0x08301d88 _ZN17CISLitSearchMatchC1Ev=0x08301d88 _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN13CLwtTextQueryC1EPKciPv=0x08cce034 _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c _ZN12CLwtCriteriaC1Ev=0x08ea0e10 _ZN12CLwtCriteriaD1Ev=0x08203350 _ZN12CLwtTextItemC1EPKc=0x08e9d280 _ZN16CLwtPositionItemC1Eii=0x08e9d2a8 memcpy=0x08049910 sprintf=0x0804bf58 strstr=0x0804ae2c strncmp=0x0804b0cc */
#include "CLwtManager.h"
#include "CISLitText.h"
#include "CLwtListReply.h"
#include "CLwtLitAccess.h"
#include "CLwtNameList.h"
#include "lwtTracing.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
int sprintf(char *target, const char *format, ...);
char *strstr(const char *text, const char *part);
int strncmp(const char *first, const char *second, unsigned size);
}

struct SLwtColumnsReply : public SLwtResult {
    enum { Type = 6 };

    unsigned long long m_types;
    int m_amount;
};

struct SLwtTextReply : public SLwtResult {
    enum { TypeName = 3, TypePhonemes = 4, TextSize = 240 };

    int m_isFound;
    char m_text[2120];
};

struct SLwtTripReply : public SLwtResult {
    enum { Type = 3 };

    int m_trip;
};

class CLwtTextItem {
public:
    CLwtTextItem(const char *text);

private:
    char m_text[264];
};

class CLwtPositionItem {
public:
    CLwtPositionItem(int x, int y);

private:
    int m_x;
    int m_y;
};

class CLwtCriteria {
public:
    enum { Country = 1, City = 2, Street = 3, Crossing = 4, House = 5, Refinement = 16, Target = 121, Position = 124 };

    CLwtCriteria();
    ~CLwtCriteria();
    int add(const int &criterion, const CLwtTextItem &item) __asm__("FUN_08ea10fc");
    int add(const int &criterion, const CLwtPositionItem &item) __asm__("FUN_08ea135c");

private:
    int m_values[519];
};

int addName(CLwtListReply *reply, const SLwtNameResult *name, int flags) __asm__("FUN_0938b49c");
int formatPhoneme(char *target, int size, char *text, int textSize, int isPlain) __asm__("FUN_08f0c69c");
int getLwtSeparator(CLwtLitAccess *access) __asm__("FUN_08f07156");

extern const short *const characterTypes __asm__("d_09a610f0");
extern const char languageFormat[] __asm__("s_0991de64");
extern const char languageSeparator[] __asm__("s_0991de6c");
extern const char itemMissing[] __asm__("s_0991de70");
extern const char goToFailed[] __asm__("s_0991dea0");
extern const char centerUsed[] __asm__("s_0991df94");
extern const char positionFormat[] __asm__("s_0991dfe8");

enum { ColumnPosition = 34, ColumnNone = 36, CharacterSpace = 32, PhonemeMark = -75, PhonemeSize = 372 };

static inline int isSpace(int character)
{
    return characterTypes[character] & CharacterSpace;
}

int CLwtManager::setColumns(const SLwtColumnsRequest *request)
{
    SLwtColumnsReply *reply = (SLwtColumnsReply *)createReply(sizeof *reply, SLwtColumnsReply::Type);
    if (reply) {
        reply->m_types = request->m_columns.m_type == ColumnPosition ? getLwtLitAccess()->getColumnFlags() : 0;
        m_columns = request->m_columns;
        if (request->m_flags & 1)
            m_columns.m_number = 0;
        if (m_columns.m_type != ColumnPosition) {
            if (getLwtLitAccess()->goTo(&m_columns, 1)) {
                if (!getLwtLitAccess()->openResult(0, &m_columns, &reply->m_types, 1, 1))
                    reply->m_types = 0;
            }
        }
    }
    return reply ? sizeof *reply : 0;
}

int CLwtManager::getPhonemes(const SLwtColumnsRequest *request)
{
    enum { LanguageAmount = 4, LanguageSize = 8 };
    SLwtTextReply *reply = (SLwtTextReply *)createReply(sizeof *reply, SLwtTextReply::TypePhonemes);
    if (reply) {
        reply->m_isFound = 0;
        reply->m_text[0] = 0;
        int separator = getLwtSeparator(getLwtLitAccess());
        swapLitTextWords((char *)request->m_columns.m_columns[request->m_columns.m_type].m_text, separator);
        char languages[LanguageAmount][LanguageSize];
        unsigned amount = 0;
        if (request->m_columns.m_type > 1) {
            CLwtColumns columns;
            columns.reset();
            columns.m_type = ColumnNone;
            if (request->m_columns.m_columns[1].m_text[0])
                columns.m_type = 1;
            else if (request->m_columns.m_columns[0].m_text[0])
                columns.m_type = 0;
            copyLitText(columns.m_columns[columns.m_type].m_text, request->m_columns.m_columns[columns.m_type].m_text, sizeof(CISLitColumnText));
            if (columns.m_type != ColumnNone) {
                CISLitSearchMatch match;
                CLwtTextQuery query(languageFormat, CLwtTextQuery::LanguageSchema, getLwtLitAccess()->getSource());
                if (getLwtLitAccess()->search(&columns, 1) && getLwtLitAccess()->find(0, 0, 0, 0, &match, 0, &query, 0)) {
                    const char *position = match.m_text + 1;
                    while (*position && position[-1] != '|')
                        position++;
                    while (amount < LanguageAmount && *position) {
                        char *target = languages[amount++];
                        for (int i = 0; i < LanguageSize - 1 && *position && *position != ';'; i++)
                            *target++ = *position++;
                        *target = 0;
                        position += *position == ';';
                    }
                }
            }
        }
        if (getLwtLitAccess()->search((CISLitColumns *)&request->m_columns, 1)) {
            CISLitSearchMatch match;
            int isMore;
            if (getLwtLitAccess()->getResult(0, 0, 0, &match, &isMore, (void *)1)) {
                const char *position = match.m_name;
                char language[LanguageSize];
                unsigned length = 0;
                for (; length < LanguageSize - 1 && *position && !isSpace(*position);)
                    language[length++] = *position++;
                language[length] = 0;
                if (length > 1) {
                    char *target = match.m_name;
                    while (*position) {
                        *target++ = *position++;
                        if (position[-1] == PhonemeMark)
                            position += length;
                    }
                    *target = 0;
                }
                if (amount == 0) {
                    if (length == 0 || !strstr(language, languageSeparator))
                        language[0] = 0;
                } else if (amount > 1) {
                    for (unsigned i = 0; i < amount; i++) {
                        if (strncmp(language, languages[i], length) == 0) {
                            copyLitText(language, languages[i], LanguageSize);
                            break;
                        }
                    }
                } else {
                    copyLitText(language, languages[0], LanguageSize);
                }
                int size = 0;
                if (language[0]) {
                    reply->m_text[0] = '(';
                    size = copyLitText(reply->m_text + 1, language, SLwtTextReply::TextSize - 1) + 1;
                    reply->m_text[size] = ')';
                    size++;
                }
                if (formatPhoneme(reply->m_text + size, SLwtTextReply::TextSize - size, match.m_name, PhonemeSize, 0) <= 0)
                    reply->m_text[0] = 0;
                reply->m_isFound = 1;
            } else {
                lwtTrace(lwtTraceInfo, itemMissing);
            }
        } else {
            lwtTrace(lwtTraceInfo, goToFailed);
        }
    }
    return reply ? sizeof *reply : 0;
}

int CLwtManager::getText(const SLwtColumnsRequest *request)
{
    SLwtTextReply *reply = (SLwtTextReply *)createReply(sizeof *reply, SLwtTextReply::TypeName);
    if (reply) {
        reply->m_isFound = 0;
        CISLitColumns columns = request->m_columns;
        if (getLwtLitAccess()->search(&columns, 1)) {
            unsigned long long types;
            if (getLwtLitAccess()->openResult(0, &columns, &types, 1, 1) && columns.m_lastType == 21) {
                reply->m_isFound = 1;
                copyLitText(reply->m_text, columns.m_text, sizeof columns.m_text);
            }
        }
    }
    return reply ? sizeof *reply : 0;
}

int CLwtManager::countResults(const SLwtColumnsRequest *request)
{
    SLwtColumnsReply *reply = (SLwtColumnsReply *)createReply(sizeof *reply, SLwtColumnsReply::Type);
    if (reply) {
        reply->m_amount = 0;
        if (getLwtLitAccess()->search((CISLitColumns *)&request->m_columns, 1)) {
            reply->m_amount = m_pool->getResultAmount();
            if (m_pool->isRootOpen()) {
                int matches;
                int texts;
                int amount;
                if (m_pool->countTexts(reply->m_amount, reply->m_amount, amount, matches, texts))
                    reply->m_amount = amount;
            }
        }
    }
    return reply ? sizeof *reply : 0;
}

int CLwtManager::startTrip(const SLwtTripRequest *const request)
{
    SLwtTripReply *reply = (SLwtTripReply *)createReply(sizeof *reply, SLwtTripReply::Type);
    if (reply) {
        reply->m_trip = 0;
        if (getLwtLitAccess()->search((CISLitColumns *)&request->m_columns, 1)) {
            CISLitSearchMatch match;
            int isFound = 0;
            if ((request->m_columns.m_type == 21 || request->m_columns.m_type == 23) != 0 || request->m_columns.m_columns[7].m_text[0])
                isFound = getLwtLitAccess()->getResult(0, 0, 0, &match, 0, 0);
            CISLitColumns columns = request->m_columns;
            unsigned long long types;
            if (getLwtLitAccess()->openResult(0, &columns, &types, 1, 1)) {
                CLwtCriteria criteria;
                if (isFound) {
                    const int criterion = CLwtCriteria::Position;
                    int amount = 0;
                    if (m_iterator->position(&match.m_first, 0, 0)) {
                        amount = m_iterator->getTileWidth();
                        for (int i = 0; i < amount; i++) {
                            int x;
                            int y;
                            if (m_iterator->getTilePosition(i, &x, &y))
                                criteria.add(criterion, CLwtPositionItem(x, y));
                        }
                    }
                    if (amount <= 0)
                        criteria.add(criterion, CLwtPositionItem(columns.m_areas[2].m_position.m_x, columns.m_areas[2].m_position.m_y));
                } else if (request->m_target[0]) {
                    criteria.add(CLwtCriteria::Target, CLwtTextItem(request->m_target));
                } else {
                    int separator = getLwtSeparator(getLwtLitAccess());
                    bool isArea = (request->m_columns.m_type - 2 <= 1) | (request->m_columns.m_type == 5);
                    if (columns.m_columns[1].m_text[0]) {
                        char text[128];
                        copyLitTextRotated(columns.m_columns[1].m_text, text, sizeof text, separator);
                        criteria.add(CLwtCriteria::Country, CLwtTextItem(text));
                    }
                    const CISLitArea *area = columns.getArea(ColumnPosition);
                    if (area) {
                        int x = area->m_position.m_x;
                        int y = area->m_position.m_y;
                        if ((x | y) == 0 && isArea) {
                            x = (area->m_lower.m_x + area->m_upper.m_x) / 2;
                            y = (area->m_lower.m_y + area->m_upper.m_y) / 2;
                            lwtTrace(lwtTraceInfo, centerUsed, x, y);
                        }
                        char text[128];
                        sprintf(text, positionFormat, x, y);
                        criteria.add(CLwtCriteria::Position, CLwtTextItem(text));
                    }
                    if (columns.m_columns[3].m_text[0]) {
                        char text[128];
                        copyLitTextRotated(columns.m_columns[3].m_text, text, sizeof text, separator);
                        criteria.add(CLwtCriteria::City, CLwtTextItem(text));
                    }
                    if (columns.m_columns[6].m_text[0]) {
                        char text[128];
                        copyLitTextRotated(columns.m_columns[6].m_text, text, sizeof text, separator);
                        criteria.add(CLwtCriteria::Refinement, CLwtTextItem(text));
                    }
                    if (columns.m_columns[24].m_text[0]) {
                        char text[128];
                        copyLitTextRotated(columns.m_columns[24].m_text, text, sizeof text, separator);
                        criteria.add(CLwtCriteria::Street, CLwtTextItem(text));
                    }
                    if (columns.m_columns[26].m_text[0]) {
                        char text[128];
                        copyLitTextRotated(columns.m_columns[26].m_text, text, sizeof text, separator);
                        criteria.add(CLwtCriteria::Crossing, CLwtTextItem(text));
                    }
                    if (columns.m_columns[27].m_text[0]) {
                        char text[128];
                        const char *house = request->m_columns.m_columns[27].m_text;
                        house = *house ? house : request->m_columns.m_columns[33].m_text;
                        copyLitText(text, house, sizeof text);
                        criteria.add(CLwtCriteria::House, CLwtTextItem(text));
                    }
                }
                reply->m_trip = m_trip.start(&criteria, request->m_handle, request->m_options, request->m_optionAmount);
            }
        }
    }
    return reply ? sizeof *reply : 0;
}

int CLwtManager::listNames(const SLwtColumnsRequest *const request)
{
    CLwtListReply *reply = (CLwtListReply *)createReply(CLwtListReply::getMaximumSize(), 0);
    int size;
    if (reply) {
        reply->init(request->m_job, request->m_handle);
        CLwtNameList list;
        list.search((CISLitColumns *)&request->m_columns, CLwtNameList::PageSize, 0, 0, 0);
        SLwtNameResult name;
        while (list.getNext(&name) && addName(reply, &name, 0)) {
        }
        size = reply->getSize();
    } else {
        size = 0;
    }
    return size;
}
