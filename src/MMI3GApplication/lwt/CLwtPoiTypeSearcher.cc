/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN13CLwtTextQueryC1EPKciPv=0x08cce034 _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c _ZN18CLwtPoiResultEntryC1Ev=0x08f1fddc sprintf=0x0804bf58 */
#include "CLwtPoiDatabase.h"
#include "CLwtPoiSearch.h"
#include "CLwtTextQuery.h"
#include "CISLitSearchPool.h"
#include "lwtTracing.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const char tooManySuperTypes[] __asm__("s_09922bd4");
extern const char tooManyTypes[] __asm__("s_09922c24");
extern const char tooManyTypesOfSuperType[] __asm__("s_09922c70");
extern const char textQueryFormat[] __asm__("s_09922cc8");
extern const char tooManySubTypes[] __asm__("s_09922cd0");
extern const char numberFormat[] __asm__("s_09922d20");

static inline int isSet(int value)
{
    return value != 0;
}

static inline int isDifferent(int first, int second)
{
    return first != second;
}

void CLwtPoiTypeSearcher::readSuperTypes()
{
    int amount = m_pool->getSuperTypes(TypeAmount, m_types, 0);
    if (amount > TypeAmount) {
        lwtTrace(lwtTraceInfo, tooManySuperTypes, TypeAmount, m_typeAmount);
        amount = TypeAmount;
    }
    m_typeAmount = amount;
}

void CLwtPoiTypeSearcher::readTypes()
{
    int amount = m_database->getTypes(TypeAmount, m_types);
    if (amount > TypeAmount) {
        lwtTrace(lwtTraceInfo, tooManyTypes, TypeAmount, m_typeAmount);
        amount = TypeAmount;
    }
    m_typeAmount = amount;
}

void CLwtPoiTypeSearcher::readTypesOfSuperType()
{
    int amount = m_pool->getCategories(m_superType, TypeAmount, m_types, 0);
    if (amount > TypeAmount) {
        lwtTrace(lwtTraceInfo, tooManyTypesOfSuperType, TypeAmount, m_typeAmount);
        amount = TypeAmount;
    }
    m_typeAmount = amount;
}

void CLwtPoiTypeSearcher::readSubTypes()
{
    if (m_pool) {
        int table;
        int level;
        int size;
        if (m_pool->getCategoryLevel(m_type, &table, &level, &size, 0)) {
            CLwtTextQuery query(textQueryFormat, SchemaCategory, m_source);
            int amount = query.getCodes(m_country, table, level, TypeAmount, m_types);
            if (amount > TypeAmount) {
                lwtTrace(lwtTraceInfo, tooManySubTypes, TypeAmount, m_typeAmount);
                amount = TypeAmount;
            }
            m_typeAmount = amount;
        }
    }
}

void CLwtPoiTypeSearcher::reportTypes()
{
    int table = m_isCategory ? TableCategories : TableTypes;
    if (m_type) {
        int level;
        int size;
        if (!m_pool->getCategoryLevel(m_type, &table, &level, &size, 0))
            return;
    }
    CLwtTextQuery query(textQueryFormat, SchemaCategory, m_source);
    for (unsigned i = 0; i < m_typeAmount; i++) {
        if (m_types[i] && m_types[i] != m_number) {
            CLwtPoiResultEntry entry;
            entry.m_index = m_types[i];
            entry.m_type = m_types[i];
            entry.m_number = 0;
            sprintf(entry.m_name, numberFormat, entry.m_type);
            if (query.convert(m_country, table, entry.m_name)) {
                char *target = entry.m_name;
                const char *source = entry.m_name;
                while (isSet(*source) & isDifferent(*source, '['))
                    source++;
                if (*source == '[') {
                    source++;
                    while (*source)
                        *target++ = *source++;
                }
                *target = 0;
                if (*entry.getName())
                    m_target->addEntry(entry);
            }
        }
    }
}

void CLwtPoiTypeSearcher::collectTypes()
{
    m_typeAmount = 0;
    while (m_typeAmount < m_found.getAmount()) {
        m_types[m_typeAmount] = m_found.getValue(m_typeAmount);
        m_typeAmount++;
    }
}

int CLwtPoiTypeSearcher::search(CLwtPoiSearchTarget *target)
{
    m_target = target;
    m_isCancelled = 0;
    m_found.clear();
    m_typeAmount = 0;
    int isFinished = 1;
    if (m_isCategory) {
        readSuperTypes();
    } else if (!m_type) {
        if (m_superType) {
            readTypesOfSuperType();
        } else if (m_isWide) {
            isFinished = m_database->searchAllTypes(m_x, m_y, m_width, this);
            if (isFinished)
                collectTypes();
        } else {
            readTypes();
        }
    } else if (m_isWide) {
        if (getCategoryTable(m_type) && m_database->openType(m_type, 0)) {
            m_database->searchNear(m_x, m_y, m_width, this);
            collectTypes();
        }
    } else {
        readSubTypes();
    }
    if (isFinished && m_typeAmount)
        reportTypes();
    return isFinished;
}

int CLwtPoiTypeSearcher::addPoi(const char *name, const char *details, int x, int y, int type, int number, CISLitDatabaseIterator *iterator)
{
    if (!m_type || m_type == type)
        m_found.add(!m_type ? type : number);
    return m_isCancelled ^ 1;
}
