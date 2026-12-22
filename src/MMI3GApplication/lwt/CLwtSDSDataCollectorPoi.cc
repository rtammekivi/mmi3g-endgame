/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN24CLwtSDSDataCollectorBaseC2Ev=0x08f20780 _ZN24CLwtSDSDataCollectorBaseD2Ev=0x08f207a4 _ZTV23CLwtSDSDataCollectorPoi=0x09921f10 _ZN23CLwtSDSDataCollectorPoiC1EP13CISLitColumnsP16CISLitSearchPoolP22CISLitDatabaseIteratorP23CLwtPoiCategorieSpelleriiii=0x08f22224 _ZN23CLwtSDSDataCollectorPoiD1Ev=0x08f22318 _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN15CLwtListRequestC1Ev=0x08f1ed6c _ZN15CLwtListRequestD1Ev=0x08f1edbc __movstrSI12_i4=0x0804d180 strlen=0x0804cc08 */
#pragma interface

#include "CISLitSearchPool.h"
#include "CLwtListRequest.h"
#include "CLwtPoiCategorieSpeller.h"
#include "CLwtSDSDataCollector.h"
#include "lwtPosition.h"
#include "lwtTracing.h"

struct SLwtConfiguration {
    int m_reserved[7];
    int m_iconSource;
};

extern "C" unsigned strlen(const char *text);

extern const SLwtConfiguration lwtConfiguration __asm__("d_098749ac");
extern const char numberedTextFormat[] __asm__("s_09921f2c");
extern const char textFormat[] __asm__("s_09921f38");
extern const char numberFormat[] __asm__("s_09921f40");
extern const char distanceFormat[] __asm__("s_09921f44");
extern const char positionFormat[] __asm__("s_09921f48");
extern const char typeNotSupported[] __asm__("s_09921f50");

static inline int isEqual(int first, int second)
{
    return first == second;
}

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

class CLwtSDSDataCollectorPoi : public CLwtSDSDataCollectorBase {
public:
    enum Kind { KindList = 1, KindCategories = 2, KindSearch = 3, KindSubcategories = 4 };
    enum { PrefixSize = 256, BufferSize = 1024, CountingMode = 2, NoCategory = -1, IconSourceRecord = 1, IconSourceCategory = 2 };

    CLwtSDSDataCollectorPoi(CISLitColumns *columns, CISLitSearchPool *pool, CISLitDatabaseIterator *iterator, CLwtPoiCategorieSpeller *speller,
                            int kind, int mode, int isComplete, int isLatin1);
    virtual ~CLwtSDSDataCollectorPoi();
    virtual int getData(int type, char *buffer, int size) __asm__("FUN_08f2275c");
    virtual int moveToFirst() __asm__("FUN_08f22560");
    virtual int moveToNext() __asm__("FUN_08f224e8");

private:
    void readRecord() __asm__("FUN_08f22390");
    int printText(const char *text, int number, char *buffer, int size) __asm__("FUN_08f226bc");

    CISLitColumns *m_columns;
    CISLitSearchPool *m_pool;
    CISLitDatabaseIterator *m_iterator;
    CLwtPoiCategorieSpeller *m_speller;
    CISLitSearch *m_search;
    unsigned m_index;
    int m_isValid;
    unsigned m_amount;
    CLwtPoiCategorie *m_categories;
    CLwtPoiCategorie **m_list;
    CISLitLocation m_last;
    CISLitLocation m_location;
    const char *m_text;
    int m_distance;
    short m_direction;
    SLwtPosition m_position;
    SLwtPosition m_currentPosition;
    int m_icon;
    int m_category;
    int m_isComplete;
    int m_isLatin1;
    int m_kind;
    int m_isList;
    int m_isSubcategory;
    char m_prefix[PrefixSize];
    CLwtListRequest m_request;
};

CLwtSDSDataCollectorPoi::CLwtSDSDataCollectorPoi(CISLitColumns *columns, CISLitSearchPool *pool, CISLitDatabaseIterator *iterator,
                                                 CLwtPoiCategorieSpeller *speller, int kind, int mode, int isComplete, int isLatin1)
    : m_columns(columns), m_pool(pool), m_iterator(iterator), m_speller(speller), m_search(0), m_index(0), m_isValid(0), m_amount(0),
      m_categories(0), m_list(0), m_text(0), m_distance(0), m_direction(0), m_position(lwtNoPosition), m_currentPosition(lwtNoPosition),
      m_icon(0), m_category(NoCategory), m_isComplete(isComplete), m_isLatin1(isLatin1), m_kind(kind), m_isList(1), m_isSubcategory(0)
{
    m_prefix[0] = 0;
    m_request.openDatabase();
    switch (m_kind) {
    case KindList:
        m_isList = mode != CountingMode;
        break;
    case KindCategories:
        m_isList = mode != CountingMode;
        break;
    case KindSubcategories:
        m_kind = KindCategories;
        m_isSubcategory = 1;
        break;
    }
}

CLwtSDSDataCollectorPoi::~CLwtSDSDataCollectorPoi()
{
    m_columns = 0;
}

void CLwtSDSDataCollectorPoi::readRecord()
{
    int isLoaded = m_iterator->position(&m_location, 0, 0);
    if (isLoaded) {
        if (lwtConfiguration.m_iconSource == IconSourceRecord) {
            m_icon = (unsigned short)m_iterator->m_tileAmount;
            m_category = m_iterator->m_firstTile;
        } else if (lwtConfiguration.m_iconSource == IconSourceCategory) {
            m_icon = m_iterator->m_firstTile;
        } else {
            m_icon = 0;
        }
        SLwtPosition start;
        SLwtPosition target;
        m_direction = 0;
        m_distance = 0;
        target.m_x = ((const int *)m_iterator->getTileArea())[0];
        target.m_y = ((const int *)m_iterator->getTileArea())[1];
        initScale(&target);
        if (m_currentPosition.m_x || m_currentPosition.m_y) {
            measureDistance(&target, &start, (unsigned *)&m_distance, &m_direction);
            m_distance = (m_distance + 5) / 10;
            m_direction = getLwtDirection(m_direction);
        }
        convertCoordinates(LwtFormatStored, target.m_x, target.m_y, LwtFormatSDS, &m_position.m_x, &m_position.m_y);
    } else {
        m_distance = 0;
        m_direction = 0;
        m_position = lwtNoPosition;
        m_icon = 0;
    }
}

int CLwtSDSDataCollectorPoi::moveToNext()
{
    int hasNext = 0;
    if (m_index < m_amount - 1) {
        m_isValid = 0;
        m_category = NoCategory;
        if (m_kind == KindSearch) {
            int state = 0;
            m_text = m_search->getNextText(&state, sizeof m_prefix, m_prefix, &m_last, &m_location, 0);
            if (!state) {
                readRecord();
                m_isValid = 1;
            }
        }
        m_index++;
        hasNext = 1;
    }
    return hasNext;
}

int CLwtSDSDataCollectorPoi::moveToFirst()
{
    int isFound = 0;
    int segment;
    if (!readCurrentPosition(&segment, &m_currentPosition, 0, LwtPositionTimeout))
        m_currentPosition = lwtNoPosition;
    m_isValid = 0;
    m_category = NoCategory;
    if (m_columns) {
        switch (m_kind) {
        case KindList: {
            int amount = m_request.request(m_columns, 1, 0);
            m_amount = amount > 0 ? (unsigned)amount : 0;
            break;
        }
        case KindCategories: {
            unsigned short amount;
            m_list = m_speller->getList(m_columns, &amount, m_isComplete);
            m_categories = m_speller->getCategories();
            m_amount = amount;
            if ((m_isList && !m_list) || !m_categories)
                m_amount = 0;
            break;
        }
        case KindSearch:
            if (m_pool->prepareTexts(m_columns, 1)) {
                m_amount = m_pool->getResultAmount();
                m_search = m_pool->getSearch();
                m_isValid = 0;
                int state = 0;
                m_text = m_search->getFirstText(&state, sizeof m_prefix, m_prefix, &m_last, &m_location, 0);
                m_search->getFirstText(0, 0, 0, 0, 0, 0);
                if (!state) {
                    readRecord();
                    m_isValid = 1;
                }
            }
            break;
        }
        if (m_amount) {
            m_index = 0;
            isFound = 1;
        }
    }
    return isFound;
}

int CLwtSDSDataCollectorPoi::printText(const char *text, int number, char *buffer, int size)
{
    char converted[BufferSize];
    int length = 0;
    if (text) {
        if (number)
            length = navPrint(buffer, size, numberedTextFormat, text, number);
        else
            length = navPrint(buffer, size, textFormat, text);
        if (m_isLatin1) {
            if (convertToUtf8(buffer, size, converted, sizeof converted))
                length = strlen(buffer);
            else
                length = 0;
        }
    } else {
        buffer[0] = 0;
    }
    return length;
}

int CLwtSDSDataCollectorPoi::getData(int type, char *buffer, int size)
{
    int length = -1;
    if (m_index < m_amount) {
        int number = 0;
        *buffer = 0;
        const char *text = 0;
        length = 0;
        const CLwtPoiCategorie *category = 0;
        if (m_kind == KindCategories) {
            if (m_isList)
                category = m_list[m_index];
            else
                category = &m_categories[m_index];
        }
        switch (type) {
        case ColumnPoiIdentifier:
            if (m_kind == KindList) {
                text = m_request.getText(m_index);
                number = m_request.getNumber(m_index);
            } else if (isEqual(m_kind, KindCategories) & isSet(category)) {
                text = category->getName();
                number = category->m_number;
            } else if (m_kind == KindSearch) {
                text = m_text;
                number = 0;
            }
            length = printText(text, number, buffer, size);
            break;
        case ColumnText:
            if (m_kind == KindList)
                text = m_request.getText(m_index);
            else if (isEqual(m_kind, KindCategories) & isSet(category))
                text = category->getName();
            else if (m_kind == KindSearch)
                text = m_text;
            length = printText(text, 0, buffer, size);
            break;
        case ColumnDirection:
            if (m_isValid)
                length = navPrint(buffer, size, numberFormat, m_direction);
            break;
        case ColumnDistance:
            if (m_isValid)
                length = navPrint(buffer, size, distanceFormat, m_distance);
            break;
        case ColumnPosition:
            if (m_isValid)
                length = navPrint(buffer, size, positionFormat, m_position.m_x, m_position.m_y);
            break;
        case ColumnIcon:
            if (m_isValid)
                length = navPrint(buffer, size, numberFormat, m_icon);
            break;
        case ColumnCategory:
            if (m_kind == KindSearch && m_category > NoCategory)
                length = navPrint(buffer, size, numberFormat, m_category);
            else if (m_kind == KindCategories && !m_isSubcategory)
                length = navPrint(buffer, size, numberFormat, category->m_number);
            break;
        case ColumnPhoneme:
            break;
        default:
            *buffer = 0;
            length = -1;
            lwtTrace(lwtTraceInfo, typeNotSupported, type);
            break;
        }
    }
    return length;
}
