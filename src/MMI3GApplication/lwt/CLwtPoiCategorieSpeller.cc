/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN23CLwtPoiCategorieSpellerC1EP13CNavDataQueue=0x08f1adf4 _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN24CLwtPoiCategorieIteratorC1EP16CLwtPoiCategoriePS1_i=0x08f1b344 _ZN24CLwtPoiCategorieIteratorD1Ev=0x08f1b364 _Znaj=0x0807e760 _ZdaPv=0x0807e79c strlen=0x0804cc08 atoi=0x0804c9d8 */
#pragma interface

#include "CISLitDatabaseIterator.h"
#include "CISLitText.h"
#include "CISLitDecodeTree.h"
#include "CLwtLitAccess.h"
#include "CLwtPoiCategorieSpeller.h"
#include "lwtTracing.h"

extern "C" {
unsigned strlen(const char *text);
int atoi(const char *text);
}

extern const char noCountCategory[] __asm__("s_09920d94");
extern const char noCountReply[] __asm__("s_09920dcc");
extern const char noListCategory[] __asm__("s_09920e14");

struct SLwtPoiCountReply {
    enum { Type = 6 };

    int m_values[5];
    int m_count;
};

struct SLwtPoiCountRequest {
    int m_values[5];
    CISLitColumns m_columns;
    int m_reserved[166];
    int m_isComplete;
};

void *createLwtReply(CNavDataQueue *queue, int size, int type) __asm__("FUN_08f07c6c");

void CLwtPoiCategorieSpeller::readLocations()
{
    CLwtPoiCategorie *categorie = m_categories;
    CISLitDatabaseIterator *iterator = getLwtLitAccess()->getIterator();
    for (unsigned short i = 0; i < m_amount; i++, categorie++) {
        if ((categorie->m_flags & CLwtPoiCategorie::FlagSubcategories) && categorie->m_location.getBlock() > -1 && iterator->position(&categorie->m_location, 0, 0)) {
            categorie->m_x = iterator->getTileArea()->m_position.m_x;
            categorie->m_y = iterator->getTileArea()->m_position.m_y;
        } else {
            categorie->m_x = 0;
            categorie->m_y = 0;
        }
    }
    m_hasLocations = 1;
}

int CLwtPoiCategorieSpeller::allocate(unsigned short amount)
{
    if (m_capacity < amount) {
        delete[] m_buffer;
        m_buffer = 0;
        m_capacity = 0;
        unsigned size = amount * sizeof(CLwtPoiCategorie);
        m_buffer = new char[size + amount * sizeof(CLwtPoiCategorie *)];
        if (m_buffer) {
            m_categories = (CLwtPoiCategorie *)m_buffer;
            m_sorted = (CLwtPoiCategorie **)(m_buffer + size);
            m_capacity = amount;
        }
    }
    return m_capacity != 0;
}

CLwtPoiCategorieSpeller::CLwtPoiCategorieSpeller(CNavDataQueue *queue)
    : m_queue(queue)
    , m_column(NoColumn)
    , m_hasLocations(0)
    , m_buffer(0)
    , m_categories(0)
    , m_sorted(0)
    , m_capacity(0)
    , m_amount(0)
    , m_categoryColumn(0)
    , m_kind(0)
    , m_isComplete(0)
    , m_name(0)
{
    m_columns.reset();
    allocate(DefaultCapacity);
}

int CLwtPoiCategorieSpeller::compare(const void *first, const void *second)
{
    CISLitDecodeTree *tree = getLwtLitAccess()->getTree();
    if (tree)
        return tree->compare(*(const unsigned char **)first, *(const unsigned char **)second, -1);
    return compareLitText(*(const char **)first, *(const char **)second);
}

CLwtPoiCategorie *CLwtPoiCategorieIterator::getNext()
{
    CLwtPoiCategorie *categorie = 0;
    if (m_index >= 0 && m_index < m_amount) {
        categorie = m_isSorted ? m_sorted[m_index] : &m_categories[m_index];
        m_index += m_step;
    }
    return categorie;
}

short CLwtPoiCategorieSpeller::findLast(const char *name, short first, int isSorted)
{
    unsigned short length = strlen(name);
    CLwtPoiCategorieIterator iterator(m_categories, m_sorted, m_amount);
    first++;
    iterator.setPosition(first, 1, isSorted);
    CLwtPoiCategorie *categorie;
    while ((categorie = iterator.getNext()) && !compareLitText(categorie->m_name, name, length))
        first++;
    first--;
    return first;
}

short CLwtPoiCategorieIterator::find(const char *name, int isSorted, int isExact)
{
    short index = 0;
    setPosition(0, 1, isSorted);
    if (isExact) {
        CLwtPoiCategorie *categorie;
        while ((categorie = getNext()) && compareLitText(categorie->getName(), name))
            index++;
    } else {
        unsigned short length = strlen(name);
        CLwtPoiCategorie *categorie;
        while ((categorie = getNext()) && compareLitText(categorie->getName(), name, length))
            index++;
    }
    return index == m_amount ? -1 : index;
}

static inline int isEqual(int first, int second)
{
    return first == second;
}

static inline int isInside(unsigned value, unsigned last)
{
    return value <= last;
}

static inline const char *getColumnText(const CISLitColumns *columns, short column, int offset)
{
    return (const char *)(column * (int)sizeof(CISLitColumnText) + (int)columns + offset);
}

int CLwtPoiCategorieSpeller::isSameSearch(const CISLitColumns *columns)
{
    int isSame = 1;
    short i = 0;
    do {
        isSame &= compareLitText(columns->m_columns[i].m_text, m_columns.m_columns[i].m_text) == 0;
        i++;
        if (i >= ColumnAmount)
            break;
    } while (isSame);
    return isSame;
}

short CLwtPoiCategorieSpeller::getCategoryColumn(const CISLitColumns *columns)
{
    short column = NoColumn;
    int number = 0;
    unsigned short i = FirstColumn;
    do {
        if (columns->m_type == i || columns->m_type == i + 1)
            column = i;
        i += 2;
    } while (isInside(i, LastColumn) & isEqual(column, NoColumn));
    if (column > 0) {
        number = atoi(getColumnText(columns, column, TextOffset));
        if (!isLitSearchAttribute(number) && number != TypeName && !(number >= FirstCustomNumber && number <= LastCustomNumber))
            column = NoColumn;
        m_kind = column >= 0 ? number : 0;
    }
    return column;
}

int CLwtPoiCategorieSpeller::prepareSearch(const CISLitColumns *columns)
{
    int type = columns->m_type;
    if (type >= FirstColumn && type <= LastColumn + 1) {
        m_categoryColumn = getCategoryColumn(columns);
        m_name = getColumnText(columns, m_categoryColumn, NextTextOffset);
    } else if (type == TypeCategory && columns->m_columns[7].m_text[0]) {
        m_kind = type;
        m_categoryColumn = type;
        m_name = columns->m_columns[TypeCategory].m_text;
    } else {
        m_categoryColumn = NoColumn;
    }
    return m_categoryColumn >= 0;
}

void *CLwtPoiCategorieSpeller::getCount(void *message)
{
    SLwtPoiCountRequest *request = (SLwtPoiCountRequest *)message;
    SLwtPoiCountReply *reply = (SLwtPoiCountReply *)createLwtReply(m_queue, sizeof *reply, SLwtPoiCountReply::Type);
    if (reply) {
        reply->m_count = 0;
        if (prepareSearch(&request->m_columns)) {
            if (buildList(&request->m_columns, request->m_isComplete)) {
                short first = findFirst(m_name, 1);
                if (first >= 0)
                    reply->m_count = findLast(m_name, first, 1) - first + 1;
            }
        } else {
            lwtTrace(lwtTraceInfo, noCountCategory);
        }
    } else {
        lwtTrace(lwtTraceInfo, noCountReply);
    }
    return reply ? (void *)sizeof *reply : 0;
}

CLwtPoiCategorie **CLwtPoiCategorieSpeller::getList(CISLitColumns *columns, unsigned short *amount, int isComplete)
{
    CLwtPoiCategorie **list = 0;
    *amount = 0;
    if (prepareSearch(columns)) {
        if (buildList(columns, isComplete)) {
            readLocations();
            list = m_sorted;
            *amount = m_amount;
        }
    } else {
        lwtTrace(lwtTraceInfo, noListCategory);
    }
    return list;
}
