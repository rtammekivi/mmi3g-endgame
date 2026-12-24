/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN13CLwtListEntryC1EPKct=0x08f1aaf8 _ZN13CLwtListEntryC1EPKcj=0x08f1aaf8 _ZN22CLwtPoiCategorieCursorC2Ev=0x08f1bcfc _ZN27CLwtPoiCategorieSpellCursorC1EP23CLwtPoiCategorieSpeller=0x08f1bd2c _ZTV27CLwtPoiCategorieSpellCursor=0x09920c08 strlen=0x0804cc08 */
#include "CISLitDatabaseIterator.h"
#include "CISLitDecodeTree.h"
#include "CISLitText.h"
#include "CLwtLitAccess.h"
#include "CLwtPoiCategorieList.h"
#include "lwtTracing.h"

extern "C" unsigned strlen(const char *text);

enum { ColumnSeparator = 9, TextSize = 120, DetailId = 516 };

extern int s_isLocated __asm__("d_09a5c170");
extern const char categoryFormat[] __asm__("s_09920c98");
extern const char locatedFormat[] __asm__("s_09920ca0");

int CLwtPoiCategorieSpellCursor::open(const char *text)
{
    m_last = -1;
    m_index = -1;
    m_first = m_speller->findFirst(text, 1);
    if (m_first >= 0) {
        m_last = m_speller->findLast(text, m_first, 1);
        if (m_last >= 0)
            m_index = m_first;
    }
    return m_last != -1;
}

int CLwtPoiCategorieListCursor::open(const char *text, short end, int isSorted)
{
    m_isSorted = isSorted;
    m_first = m_speller->findFirst(text, isSorted);
    if (m_first >= 0) {
        m_index = m_first;
        m_end = end;
    }
    return m_index != -1;
}

CLwtPoiCategorie *CLwtPoiCategorieWriter::findPrevious(CLwtPoiCategorieCursor *cursor, int length)
{
    CLwtPoiCategorie *categorie;
    while ((categorie = cursor->getPrevious()) != 0) {
        if (!length)
            break;
        if (compareLitText(m_text, categorie->getName(), length) == 0)
            break;
    }
    return categorie;
}

CLwtPoiCategorie *CLwtPoiCategorieWriter::findNext(CLwtPoiCategorieCursor *cursor, int length)
{
    CLwtPoiCategorie *categorie;
    while ((categorie = cursor->getNext()) != 0) {
        if (!length)
            break;
        if (compareLitText(m_text, categorie->getName(), length) == 0)
            break;
    }
    return categorie;
}

unsigned short CLwtPoiCategorieWriter::writeList(CLwtPoiCategorieCursor *cursor, int isBackward)
{
    int length = m_text && *m_text ? strlen(m_text) : 0;
    unsigned short count = 0;
    unsigned remaining = m_maximum;
    CLwtPoiCategorie *categorie;
    m_hasNext = 0;
    m_hasPrevious = 0;
    if (isBackward) {
        for (; remaining && (categorie = findPrevious(cursor, length)) != 0 && addEntry(m_reply, categorie); remaining--, count++)
            ;
        m_hasPrevious = findPrevious(cursor, length) != 0;
        cursor->moveToFirst();
        findNext(cursor, length);
        m_hasNext = findNext(cursor, length) != 0;
    } else {
        for (; remaining && (categorie = findNext(cursor, length)) != 0 && addEntry(m_reply, categorie); remaining--, count++)
            ;
        m_hasNext = findNext(cursor, length) != 0;
        cursor->moveToFirst();
        findPrevious(cursor, length);
        m_hasPrevious = findPrevious(cursor, length) != 0;
    }
    return count;
}

CLwtPoiCategorieSpellCursor::CLwtPoiCategorieSpellCursor(CLwtPoiCategorieSpeller *speller)
    : m_speller(speller)
    , m_first(-1)
    , m_last(-1)
    , m_index(-1)
{
}

void CLwtPoiCategorieSpellCursor::moveToFirst()
{
    m_index = m_first;
}

void CLwtPoiCategorieSpellCursor::moveToLast()
{
    m_index = m_last;
}

int CLwtPoiCategorieSpellCursor::getAmount()
{
    if (m_last >= m_first && m_first >= 0)
        return m_last - m_first + 1;
    return 0;
}

CLwtPoiCategorie *CLwtPoiCategorieListCursor::getNext()
{
    CLwtPoiCategorie *categorie = 0;
    if (m_index >= 0 && m_index < m_end) {
        categorie = m_isSorted ? m_speller->getSortedCategories()[m_index] : &m_speller->getCategories()[m_index];
        m_index++;
    }
    return categorie;
}

CLwtPoiCategorie *CLwtPoiCategorieListCursor::getPrevious()
{
    CLwtPoiCategorie *categorie = 0;
    if (m_index >= 0 && m_index < m_end) {
        categorie = m_isSorted ? m_speller->getSortedCategories()[m_index] : &m_speller->getCategories()[m_index];
        m_index--;
    }
    return categorie;
}

void CLwtPoiCategorieListCursor::moveToFirst()
{
    m_index = m_first;
}

void CLwtPoiCategorieListCursor::moveToLast()
{
    m_index = m_end - 1;
}

int CLwtPoiCategorieWriter::addEntry(CLwtListReply *reply, const CLwtPoiCategorie *const categorie)
{
    int space;
    void *entry = reply->reserveEntry(&space);
    if (entry) {
        char text[TextSize];
        navPrint(text, TextSize, categoryFormat, categorie->m_name, ColumnSeparator, categorie->m_number);
        if (s_isLocated) {
            const CISLitLocation *location = &categorie->m_location;
            if (location->m_block >= 0) {
                CISLitDatabaseIterator *iterator = getLwtLitAccess()->getIterator();
                if (iterator->position(location, 0, 0)) {
                    char located[TextSize];
                    navPrint(located, TextSize, locatedFormat, text, ColumnSeparator, DetailId, iterator->getName());
                    copyLitText(text, located, TextSize);
                }
            }
        }
        new (entry) CLwtListEntry(text, categorie->m_flags);
        reply->commitEntry(140);
    }
    return entry != 0;
}
