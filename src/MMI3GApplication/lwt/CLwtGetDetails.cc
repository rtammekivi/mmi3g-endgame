/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN17CISLitSearchMatchC1Ev=0x08301d88 strlen=0x0804cc08 memcpy=0x08049910 memset=0x0804b7cc */
#include "CLwtGetDetails.h"
#include "CLwtLitAccess.h"
#include "lwtTracing.h"

extern "C" {
unsigned strlen(const char *text);
void *memset(void *target, int value, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
}

int getLwtSeparator(CLwtLitAccess *access) __asm__("FUN_08f07156");
void rotateColumns(CISLitColumns *columns) __asm__("FUN_08f0bbcc");
int completeAddress(CISLitColumns *columns) __asm__("FUN_08f0c368");
void finishResult(CLwtLitAccess *access) __asm__("FUN_08f09640");

extern const char s_noCenter[] __asm__("s_0991e728");
extern const char s_positionTaken[] __asm__("s_0991e7a0");

unsigned CLwtGetDetails::rateMatch(const char *name, const char *text)
{
    unsigned rating = 255;
    if (compareLitText(name, text) == 0)
        rating = 0;
    else if (compareLitText(name, text, strlen(name)) == 0)
        rating = 128;
    return rating;
}

void CLwtGetDetails::alterCityPosition(SLwtCoordinates *position)
{
    m_columns->m_type = 6;
    if (getLwtLitAccess()->search(m_columns, 1)) {
        CISLitSearchMatch match;
        CISLitSearch *search = getLwtLitAccess()->getPool()->getSearch();
        if (search) {
            const char *text = m_columns->m_columns[3].m_text;
            const char *name = search->getFirstText(0, 0, 0, 0, 0, 0);
            unsigned best = 255;
            char center[CISLitColumns::TextSize];
            center[0] = *s_noCenter;
            memset(center + 1, 0, sizeof center - 1);
            while ((name && best) != 0) {
                unsigned rating = rateMatch(name, text);
                if (rating < best) {
                    copyLitText(center, name, CISLitColumns::TextSize);
                    best = rating;
                }
                name = search->getNextText(0, 0, 0, 0, 0, 0);
            }
            if (center[0]) {
                unsigned long long types = 0;
                copyLitText(m_columns->m_columns[6].m_text, center, CISLitColumns::TextSize);
                if (getLwtLitAccess()->search(m_columns, 1) && getLwtLitAccess()->openResult(0, m_columns, &types, 1, 1)) {
                    const SLwtCoordinates *area = (const SLwtCoordinates *)m_columns->getArea(34);
                    if (area) {
                        lwtTrace(lwtTraceInfo, s_positionTaken, position->m_x = area->m_x, position->m_y = area->m_y, center);
                    }
                }
            }
        }
    }
}

int CLwtGetDetails::handleRequest(CNavDataQueue *queue)
{
    SLwtDetailsRequest &request = *(SLwtDetailsRequest *)getRequest(queue);
    SLwtDetailsResult *result = (SLwtDetailsResult *)getResultMessage(&request, sizeof *result, SLwtDetailsResult::Type);
    if (result) {
        CISLitColumns *columns = &request.m_columns;
        result->m_columns.m_type = 36;
        bool isPoiName = false;
        if (request.m_columns.m_type == 3 && request.m_columns.m_columns[0].m_text[0]) {
            int separator;
            if (request.m_columns.m_columns[2].m_text[0]
                || (separator = getLwtSeparator(getLwtLitAccess()), containsLitCharacter(request.m_columns.m_columns[3].m_text, separator)))
                isPoiName = true;
        }
        if (columns->m_columns[4].m_text[0] || isPoiName) {
            if (request.m_columns.m_type - 4 <= 1 || isPoiName) {
                memcpy(m_columns, columns, sizeof *m_columns);
                if (getLwtLitAccess()->getPool()->openStreet(m_columns))
                    columns = m_columns;
            } else {
                columns = 0;
            }
        }
        if (columns && getLwtLitAccess()->goTo(columns, 1)) {
            unsigned long long types;
            if (getLwtLitAccess()->openResult(0, &result->m_columns, &types, 1, 1)) {
                rotateColumns(&result->m_columns);
                if ((request.m_columns.m_type == 3 || request.m_columns.m_type == 5) != 0 || request.m_columns.m_type == 4) {
                    memcpy(m_columns, &result->m_columns, sizeof *m_columns);
                    alterCityPosition((SLwtCoordinates *)&result->m_columns.m_areas[1]);
                } else if (result->m_columns.m_columns[26].m_text[0] || result->m_columns.m_columns[27].m_text[0]) {
                    finishResult(getLwtLitAccess());
                    const char *text = columns->m_columns[27].m_text;
                    text = *text ? text : columns->m_columns[33].m_text;
                    copyLitText(result->m_columns.m_columns[27].m_text, text, CISLitColumns::TextSize);
                    if (!completeAddress(&result->m_columns))
                        result->m_columns.m_type = 36;
                }
            }
        }
        releaseResultMessage(&request, sizeof *result);
    }
    return 1;
}
