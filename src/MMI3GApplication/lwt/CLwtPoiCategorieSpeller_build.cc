/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN16SLwtSearchResultC1Ev=0x08f1aa98 _ZN13CLwtTextQueryC1EPKciPv=0x08cce034 _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c memcpy=0x08049910 qsort=0x08049718 */
#pragma interface

#include "CLwtLitAccess.h"
#include "CLwtPoiCategorieSpeller.h"
#include "lwtText.h"
#include "lwtTracing.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
void qsort(void *values, unsigned amount, unsigned size, int (*compare)(const void *, const void *));
}

enum { ResultAmount = 10, CategorySchema = 6000 };

extern const char queryFormat[] __asm__("s_09920cac");
extern const char numberFormat[] __asm__("d_09920cb4");
extern const char noCategories[] __asm__("s_09920cb8");
extern const char resizeFailed[] __asm__("s_09920d00");
extern const char searchFailed[] __asm__("s_09920d58");
extern const char isCaseIgnored __asm__("d_09874973");

struct SLwtSearchResult {
    SLwtSearchResult();

    int m_number;
    CISLitLocation m_location;
    int m_isLeaf;
    int m_reserved[2];
};

int getLitResultAmount(CISLitSearchPool *pool) __asm__("FUN_08f0dd74");
void formatText(char *text, const char *format, ...) __asm__("FUN_08e85900");
char toLowerCase(char character) __asm__("FUN_08cd05ac");

static inline int isSet(int value)
{
    return value != 0;
}

static inline int isPositive(int value)
{
    return value > 0;
}

static inline int isDifferent(int first, int second)
{
    return first != second;
}

int CLwtPoiCategorieSpeller::buildList(CISLitColumns *const columns, int isComplete)
{
    int isBuilt = 1;
    unsigned short i;
    if (m_column != columns->m_number || !isSameSearch(columns) || m_isComplete != isComplete) {
        CLwtColumns search;
        m_hasLocations = 0;
        search.reset();
        search.m_number = columns->m_number;
        for (i = 0; i <= m_categoryColumn; i++)
            copyLitText(search.m_columns[i].m_text, columns->m_columns[i].m_text, CLwtPoiCategorie::TextSize);
        if (columns->m_type != TypeCategory)
            search.m_type = m_categoryColumn + 1;
        else
            search.m_type = TypeCategory;
        isBuilt = 0;
        CISLitSearchPool *pool = getLwtLitAccess()->getPool();
        if (pool->prepare(&search, 1)) {
            int amount = getLitResultAmount(pool);
            if (amount > 0 && allocate(amount)) {
                CLwtTextQuery query(queryFormat, CategorySchema, getLwtLitAccess()->getSource());
                SLwtSearchResult results[ResultAmount];
                CLwtPoiCategorie *categorie = m_categories;
                int isMore;
                unsigned count = 1;
                int first = 0;
                m_amount = 0;
                while (isPositive(amount) & isSet(count)) {
                    count = (unsigned short)pool->getResults(first, first + ResultAmount - 1, (CISLitSearchResult *)results, &isMore);
                    for (i = 0; i < count; i++, first++) {
                        if (results[i].m_number == isComplete) {
                            amount--;
                            continue;
                        }
                        categorie->m_number = results[i].m_number;
                        categorie->m_location = results[i].m_location;
                        if (results[i].m_isLeaf || columns->m_type == TypeCategory)
                            categorie->m_flags = 0;
                        else
                            categorie->m_flags = CLwtPoiCategorie::FlagSubcategories;
                        formatText(categorie->m_name, numberFormat, categorie->m_number);
                        if (query.convert(search.m_number, m_kind == TypeCategory ? 2 : m_kind, categorie->m_name)) {
                            char *target = categorie->m_name;
                            const char *source = categorie->m_name;
                            while (isSet(*source) & isDifferent(*source, '['))
                                source++;
                            if (*source == '[') {
                                source++;
                                while (isSet(*source) & isDifferent(*source, ']'))
                                    *target++ = *source++;
                            }
                            *target = 0;
                            if (isCaseIgnored) {
                                for (target = categorie->m_name; *target; target++)
                                    *target = toLowerCase(*target);
                            }
                        } else {
                            formatText(categorie->m_name, numberFormat, categorie->m_number);
                        }
                        if (categorie->m_name[0]) {
                            categorie++;
                            m_amount++;
                        }
                        amount--;
                    }
                }
                if (m_amount) {
                    for (i = 0; i < m_amount; i++)
                        m_sorted[i] = &m_categories[i];
                    qsort(m_sorted, m_amount, sizeof *m_sorted, compare);
                    memcpy(&m_columns, columns, sizeof m_columns);
                    m_column = columns->m_number;
                    m_isComplete = isComplete;
                    isBuilt = 1;
                } else {
                    lwtTrace(lwtTraceInfo, noCategories, amount);
                }
            } else {
                lwtTrace(lwtTraceInfo, resizeFailed, amount);
            }
        } else {
            lwtTrace(lwtTraceInfo, searchFailed);
        }
    }
    return isBuilt;
}
