/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN14SLwtNameResultC1Ev=0x08301d88 */
#pragma interface

#include "CLwtHNRRange.h"
#include "CLwtNameList.h"
#include "CLwtTextQuery.h"
#include "lwtTracing.h"

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int navPrint(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int getLitResultAmount(CISLitSearchPool *pool) __asm__("FUN_08f0dd74");

extern const char numberFormat[] __asm__("s_0991fc98");
extern const char noMixer[] __asm__("s_0991fc9c");
extern const char noRequest[] __asm__("s_0991fcd4");
extern const char noReply[] __asm__("s_0991fd10");

struct SLwtRangeRequest : public SLwtRequest {
    int m_16;
    CLwtColumns m_columns;
};

struct SLwtRangeResult : public SLwtResult {
    enum { Type = 4 };

    int m_isValid;
    char m_lowest[CLwtHNRRange::NumberSize];
    char m_highest[CLwtHNRRange::NumberSize];
    int m_values[522];
};

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

static inline int isDifferent(int first, int second)
{
    return first != second;
}

static inline int getMinimum(int second, int first)
{
    if (first > second)
        first = second;
    return first;
}

static inline int getMaximum(int second, int first)
{
    if (first < second)
        first = second;
    return first;
}

void CLwtHNRRange::addRange(const char *text)
{
    int number;
    if (scanText(text, numberFormat, &number) == 1) {
        m_lowest = getMinimum(number, m_lowest);
        m_highest = getMaximum(number, m_highest);
        while (isDifferent(*text, 0) & isDifferent(*text, '.'))
            text++;
        while (*text == '.')
            text++;
        if (*text && scanText(text, numberFormat, &number) == 1) {
            m_lowest = getMinimum(number, m_lowest);
            m_highest = getMaximum(number, m_highest);
        }
    }
}

int CLwtHNRRange::handleRequest(CNavDataQueue *queue)
{
    int isHandled = 0;
    SLwtRangeRequest *request = (SLwtRangeRequest *)getRequest(queue);
    SLwtRangeResult *result = (SLwtRangeResult *)getResultMessage(request, sizeof *result, SLwtRangeResult::Type);
    if (isSet(request) & isSet(result)) {
        result->m_isValid = 0;
        m_lowest = 0x7fffffff;
        m_highest = -0x7fffffff;
        if (m_pool && m_pool->prepare(&request->m_columns, 1)) {
            int first = 0;
            SLwtNameResult results[PageSize];
            int amount = getLitResultAmount(m_pool);
            while (first < amount) {
                int count = m_pool->find(first, first + PageSize - 1, 0, 0, (CISLitSearchMatch *)results, 0, 0, 0);
                first += count;
                for (int i = 0; i < count; i++)
                    addRange(results[i].m_name);
            }
            result->m_isValid = 1;
            char *text = result->m_lowest;
            navPrint(text, sizeof result->m_lowest, numberFormat, m_lowest);
            text = result->m_highest;
            navPrint(text, sizeof result->m_highest, numberFormat, m_highest);
            releaseResultMessage(request, sizeof *result);
            isHandled = 1;
        } else {
            lwtTrace(lwtTraceInfo, noMixer);
        }
    } else {
        if (!request)
            lwtTrace(lwtTraceInfo, noRequest);
        if (!result)
            lwtTrace(lwtTraceInfo, noReply);
    }
    return isHandled;
}
