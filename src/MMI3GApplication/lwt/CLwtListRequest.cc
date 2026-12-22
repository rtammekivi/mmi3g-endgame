/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN16SLwtSearchResultC1Ev=0x08f1aa98 memcpy=0x08049910 sprintf=0x0804bf58 */
#pragma interface

#include "CLwtListRequest.h"
#include "CLwtLitAccess.h"
#include "CLwtNameTable.h"
#include "lwtTracing.h"

extern "C" {
int sprintf(char *text, const char *format, ...);
}

struct SLwtSearchResult : public CISLitSearchResult {
    SLwtSearchResult();
};

extern const char categoryFormat[] __asm__("s_099215f8");
extern const char indexFormat[] __asm__("s_09921600");

static inline int isDifferent(int first, int second)
{
    return first != second;
}

void CLwtListRequest::readItems(const CISLitSearchResult *results, unsigned amount, short country)
{
    CLwtListItem *item = m_items;
    CLwtNameTable *table = getLwtLitAccess()->getNameTable();
    table->setFormat(categoryFormat);
    table->setSchema(CLwtNameTable::SchemaCategory);
    for (unsigned short i = 0; i < amount; i++, item++) {
        item->m_number = results[i].m_number;
        sprintf(item->m_text, indexFormat, results[i].m_number & ~4096);
        if (table->convert(country, 0, item->m_text)) {
            const char *source = item->m_text;
            char *target = item->m_text;
            while (isDifferent(*source, 0) & isDifferent(*source, '['))
                source++;
            if (*source == '[') {
                source++;
                while (isDifferent(*source, 0) & isDifferent(*source, ']'))
                    *target++ = *source++;
            }
            *target = 0;
        }
    }
}

