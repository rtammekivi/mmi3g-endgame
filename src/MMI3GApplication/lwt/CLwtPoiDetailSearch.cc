/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN13SLwtAttributeC1Ev=0x08f1aa98 _ZN18CLwtPoiResultEntryC1Ev=0x08f1fddc _ZN18CLwtPoiResultEntryC1ERK12SLwtPositionRK14CISLitLocationPKcS7_iiis=0x08f2426c _ZN17CLwtPoiResultListC1EP18CLwtPoiResultEntryPS1_tt=0x08f2b7b4 _ZN17CLwtPoiResultListD1Ev=0x08f2b7e0 _ZN13CLwtTextQueryC1EPKciPv=0x08cce034 _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c _ZN14SLwtNameResultC1Ev=0x08301d88 _ZN12CLwtNameListC1Ev=0x08f1f4cc _ZN12CLwtNameListD1Ev=0x08f1f56c sprintf=0x0804bf58 memcpy=0x08049910 */
#include "CLwtLitAccess.h"
#include "CLwtPoiDetailSearch.h"
#include "CLwtPoiResultHandlers.h"
#include "lwtText.h"

extern "C" {
int sprintf(char *text, const char *format, ...);
void *memcpy(void *target, const void *source, unsigned size);
}

struct SLwtAttribute {
    SLwtAttribute();

    int m_number;
    CISLitLocation m_location;
    int m_reserved[3];
};

extern const char typeNameFormat[] __asm__("s_099227d8");
extern const char categoryFormat[] __asm__("s_099227e4");
extern const char numberFormat[] __asm__("s_099227ec");

void setLwtPosition(SLwtPosition *position, int x, int y) __asm__("FUN_0827c3b8");

static inline int isSet(int value)
{
    return value != 0;
}

static inline int isDifferent(int first, int second)
{
    return first != second;
}

static inline int isSameLocation(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && (unsigned short)first.m_index == (unsigned short)second.m_index;
}

void CLwtPoiDetailSearch::sendType(const SLwtPoiRequest &request, const CLwtPoiResultEntry *entry, int isChild)
{
    CLwtPoiResultEntry result;
    result.setIndex(0);
    result.setType(isChild ? ChildType : ParentType, 0);
    char text[TextSize];
    getLwtText(text, sizeof text, TypeSchema, request.m_country, 0, result.getType());
    char *end = text;
    while (isSet(*end) & isDifferent(*end, '\t'))
        end++;
    *end = 0;
    sprintf(result.m_name, typeNameFormat, text, '\t', result.getType());
    CLwtPoiResultEntry *sorted;
    CLwtPoiResultList list(&result, &sorted, 1, 1);
    list.sort();
    getLwtPoiResultHandlers()->finish(request, &list);
}

void CLwtPoiDetailSearch::sendCategories(const SLwtPoiRequest &request, const CLwtPoiResultEntry *entry)
{
    m_columns.m_type = AttributeColumn;
    m_columns.m_columns[AttributeColumn].m_text[0] = 0;
    m_columns.m_columns[NameColumn].m_text[0] = 0;
    if (getLwtLitAccess()->search(&m_columns, 1)) {
        m_list.clear();
        SLwtAttribute attributes[AttributeAmount];
        int amount = getLwtLitAccess()->getPool()->getResults(0, AttributeAmount - 1, (CISLitSearchResult *)attributes, 0);
        if (amount > 0) {
            CLwtTextQuery query(categoryFormat, CategorySchema, getLwtLitAccess()->getSource());
            for (int i = 0; i < amount; i++) {
                CLwtPoiResultEntry result;
                result.m_index = amount;
                result.m_type = attributes[i].m_number;
                result.m_number = 0;
                sprintf(result.m_name, numberFormat, result.getType());
                if (query.convert(request.m_country, 2, result.m_name)) {
                    char *target = result.m_name;
                    const char *source = result.m_name;
                    while (isSet(*source) & isDifferent(*source, '['))
                        source++;
                    if (*source == '[') {
                        source++;
                        while (*source)
                            *target++ = *source++;
                    }
                    *target = 0;
                }
                m_list.add(result, 0);
            }
            m_list.setIterator(getLwtLitAccess()->getIterator());
            m_list.load(0);
        }
        getLwtPoiResultHandlers()->finish(request, &m_list);
    } else {
        failLwtPoiRequest(request);
    }
}

int CLwtPoiDetailSearch::openEntry(const CLwtPoiResultEntry *entry)
{
    int isOpen = 1;
    if (!isSameLocation(entry->getLocation(), m_location)) {
        if (getLwtLitAccess()->openLocation(&entry->getLocation(), &m_columns))
            memcpy(&m_location, &entry->getLocation(), 6);
        else
            isOpen = 0;
    }
    return isOpen;
}

void CLwtPoiDetailSearch::addName(const SLwtNameResult *result)
{
    CISLitDatabaseIterator *iterator = getLwtLitAccess()->getIterator();
    if (getLwtLitAccess()->position((const CISLitLocation *)result->m_first, 0, 0)) {
        SLwtPosition position;
        short direction;
        unsigned distance;
        setLwtPosition(&position, iterator->getTileArea()->m_position.m_x, iterator->getTileArea()->m_position.m_y);
        measureDistance(&position, &m_position, &distance, &direction);
        CLwtPoiResultEntry entry(position, *(const CISLitLocation *)result->m_first, result->m_name, iterator->getName(), iterator->getFirstTile(), iterator->getLastTile(), distance,
                                 direction);
        entry.m_elementAmount = (unsigned short)iterator->m_tileAmount;
        entry.setHasDetails(0);
        m_list.add(entry, 0);
    }
}

void CLwtPoiDetailSearch::sendNames(const SLwtPoiRequest &request, const CLwtPoiResultEntry *entry)
{
    copyLitText(m_columns.m_columns[AttributeColumn].m_text, request.m_phone, TextSize);
    m_columns.m_type = NameColumn;
    const char *name = 0;
    m_columns.m_columns[NameColumn].m_text[0] = 0;
    if (getLwtLitAccess()->search(&m_columns, 1)) {
        SLwtNameResult result;
        CLwtNameList names;
        names.search(&m_columns, NameAmount, 0, 0, name);
        m_list.clear();
        while (names.getNext(&result))
            addName(&result);
        m_list.load(0);
        getLwtPoiResultHandlers()->add(request, 1);
        getLwtPoiResultHandlers()->finish(request, &m_list);
    } else {
        failLwtPoiRequest(request);
    }
}

void CLwtPoiDetailSearch::sendDetails(const SLwtPoiRequest &request, const CLwtPoiResultEntry *entry)
{
    if (openEntry(entry)) {
        setLwtPosition(&m_position, request.getX(), request.getY());
        switch (request.m_1728) {
        case 1:
            sendType(request, entry, 0);
            break;
        case 2:
            sendCategories(request, entry);
            break;
        case 3:
            sendType(request, entry, 1);
            break;
        case 4:
            sendNames(request, entry);
            break;
        case 0:
        case 5:
            failLwtPoiRequest(request);
            break;
        }
    } else {
        failLwtPoiRequest(request);
    }
}
