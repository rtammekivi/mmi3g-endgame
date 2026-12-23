/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN14SLwtNameResultC1Ev=0x08301d88 memcpy=0x08049910 */
#pragma interface

#include "CLwtNameList.h"
#include "CLwtSpellChars.h"
#include "CLwtTextQuery.h"
#include "lwtTracing.h"

extern const char noSpellResult[] __asm__("s_09920bc0");

struct SLwtNameKey {
    unsigned short m_values[3];
};

struct SLwtSpellRequest : public SLwtRequest {
    enum { CountingShift = 1 };

    int m_16;
    CLwtColumns m_columns;
    int m_sortFlags;
    unsigned m_flags;
};

struct SLwtSpellResult : public SLwtResult {
    enum { Type = 4, CharacterAmount = 256, StatisticSize = 1536 };

    int m_isValid;
    char m_characters[CharacterAmount];
    char m_statistics[StatisticSize];
    int m_values[82];
};

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

int CLwtSpellChars::openDatabase()
{
    int isOpen = CLwtJobBase::openDatabase();
    if (m_pool)
        m_isUtf8 = (unsigned)m_pool->getLowestValue(0) >> 28 & 1;
    return isOpen;
}

int CLwtSpellChars::findName(CISLitLocation *location, const char *text)
{
    int isFound = 0;
    CLwtColumns columns;
    if (text) {
        location->reset();
        isFound = 1;
        columns.reset();
        columns.m_type = 1;
        columns.m_number = 0;
        copyLitText(columns.m_columns[1].m_text, text, CISLitColumns::TextSize);
        SLwtNameResult result;
        if (m_pool->prepare(&columns, 1) && m_pool->findOne(0, 0, 0, (CISLitSearchMatch *)&result, 0, 0))
            *(SLwtNameKey *)location = *(const SLwtNameKey *)result.m_first;
    }
    return isFound;
}

int CLwtSpellChars::handleRequest(CNavDataQueue *queue)
{
    SLwtSpellRequest *request = (SLwtSpellRequest *)getRequest(queue);
    SLwtSpellResult *result = (SLwtSpellResult *)getResultMessage(request, sizeof *result, SLwtSpellResult::Type);
    if (isSet(request) & isSet(result)) {
        result->m_isValid = 0;
        getSpellChars(&request->m_columns, result->m_characters, sizeof result->m_characters, request->m_flags >> 1 & 1 ? result->m_statistics : 0,
                      request->m_flags >> 1 & 1 ? sizeof result->m_statistics : 0);
        result->m_isValid = 1;
        releaseResultMessage(request, sizeof *result);
    } else {
        lwtTrace(lwtTraceInfo, noSpellResult);
    }
    return 0;
}
