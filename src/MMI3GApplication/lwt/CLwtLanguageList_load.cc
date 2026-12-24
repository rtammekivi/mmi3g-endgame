/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN17CISLitSearchMatchC1Ev=0x08301d88 _ZN13CLwtTextQueryC1EPKciPv=0x08cce034 _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c strstr=0x0804ae2c */
#include "CISLitSearchPool.h"
#include "CLwtLanguageList.h"
#include "CLwtTextQuery.h"

extern "C" char *strstr(const char *text, const char *part);

extern const char languageFormat[] __asm__("s_09a1e3b8");
extern const char listStart[] __asm__("d_09a1e3c0");
extern const char listSeparator[] __asm__("d_09a1e3c4");

static inline int isSet(int value)
{
    return value != 0;
}

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

void CLwtLanguageList::load(const char *text, CISLitSearchPool *pool, void *source)
{
    m_amount = 0;
    if (text && (isSet(*text) & isSet(pool))) {
        CLwtColumns columns;
        columns.reset();
        columns.m_number = 0;
        columns.m_type = 1;
        copyLitText(columns.m_columns[1].m_text, text, CISLitColumns::TextSize);
        int isFound = pool->prepare(&columns, 1);
        if (!isFound) {
            columns.m_columns[1].m_text[0] = 0;
            columns.m_type = 0;
            copyLitText(columns.m_columns[0].m_text, text, CISLitColumns::TextSize);
            isFound = pool->prepare(&columns, 1);
        }
        if (isFound) {
            CISLitSearchMatch matches[1];
            CLwtTextQuery query(languageFormat, CLwtTextQuery::LanguageSchema, source);
            if (pool->find(0, 0, 0, 0, matches, 0, (CISLitCodeTable *)&query, 0)) {
                char *language = strstr(matches[0].m_text, listStart);
                if (language && *++language) {
                    char *next = strstr(matches[0].m_text, listSeparator);
                    do {
                        if (next)
                            *next = 0;
                        copyLitText(m_languages[m_amount], language, LanguageSize);
                        m_amount++;
                        if (!next)
                            break;
                        language = next + 1;
                        next = strstr(language, listSeparator);
                    } while (language && *language);
                }
            }
        }
    }
}
