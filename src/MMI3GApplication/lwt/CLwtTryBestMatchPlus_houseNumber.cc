/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/lwt */
/* asmtree-syms: _ZN14SLwtNameResultC1Ev=0x08301d88 sprintf=0x0804bf58 memset=0x0804b7cc __movstrSI12_i4=0x0804d180 */
#include "CLwtLitAccess.h"
#include "CLwtTryBestMatchPlus.h"
#include "CLwtNameList.h"

enum { Unlimited = 0x7fffffff };

extern "C" {
int sprintf(char *text, const char *format, ...);
void *memset(void *target, int value, unsigned size);
}

int formatNumber(char *text, const char *format, unsigned number) __asm__("sprintf");
int scanText(const char *text, const char *format, ...) __asm__("FUN_08e856e8");

extern const char numberFormat[] __asm__("s_0991ef00");

int CLwtTryBestMatchPlus::resolveHouseNumber(int isNearest)
{
    int isFound = 0;
    if (m_instance) {
        unsigned number = 0;
        unsigned best = 0;
        int bestDistance = Unlimited;
        const char *digits = m_instance->m_search.m_columns[ColumnHouseNumber].m_text;
        while (*digits) {
            scanText(digits++, numberFormat, &number);
            if (number)
                break;
        }
        if (number) {
            m_instance->m_search.m_type = ColumnHouseNumber;
            formatNumber(m_instance->m_search.m_columns[ColumnHouseNumber].m_text, numberFormat, number);
            {
                unsigned short characters[256];
                bool isMissing = true;
                if (getLwtLitAccess()->search(&m_instance->m_search, 1)) {
                    getLwtLitAccess()->getNextCharacters(&m_instance->m_search, 0, characters, 256, 1);
                    if (!characters[0])
                        isMissing = false;
                }
                if (isMissing) {
                    if (isNearest) {
                        m_instance->m_search.m_columns[ColumnHouseNumber].m_text[0] = 0;
                        m_instance->m_search.m_type = ColumnHouseNumber;
                        if (getLwtLitAccess()->search(&m_instance->m_search, 1)) {
                            int first = 0;
                            SLwtNameResult results[PageSize];
                            int amount = m_pool->getResultAmount();
                            while (first < amount) {
                                int count = getLwtLitAccess()->find(first, first + PageSize - 1, 0, 0, results, 0, 0, 0);
                                first += count;
                                for (int i = 0; i < count; i++) {
                                    unsigned nearest;
                                    int distance = getRangeDistance(number, results[i].m_name, &nearest);
                                    if (distance < bestDistance) {
                                        bestDistance = distance;
                                        best = nearest;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    best = number;
                }
            }
            if (best) {
                char text[TextSize];
                memset(text, 0, TextSize);
                sprintf(text, numberFormat, best);
                copyLitText(m_instance->m_search.m_columns[ColumnHouseNumber].m_text, text, TextSize);
                isFound = 1;
            }
        }
    }
    return isFound;
}
