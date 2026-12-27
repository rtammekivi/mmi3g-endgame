/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN17CLwtPoiResultListC1EP18CLwtPoiResultEntryPS1_tt=0x08f2b7b4 _ZN17CLwtPoiResultListD1Ev=0x08f2b7e0 _ZN18CLwtPoiResultEntryC1Ev=0x08f1fddc _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN20CLwtPoiEntryIteratorC1EP18CLwtPoiResultEntryPS1_i=0x08f25c08 _ZN20CLwtPoiEntryIteratorD1Ev=0x08f25c28 _Znaj=0x0807e760 _ZdaPv=0x0807e79c qsort=0x08049718 memcpy=0x08049910 sprintf=0x0804bf58 strlen=0x0804cc08 __movstrSI12_i4=0x0804d180 */
#include "CISLitDecodeTree.h"
#include "CLwtLitAccess.h"
#include "CLwtPoiSearchResult.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
void qsort(void *elements, unsigned amount, unsigned size, int (*compare)(const void *, const void *));
int sprintf(char *buffer, const char *format, ...);
unsigned strlen(const char *text);
}

inline void *operator new(unsigned, void *place)
{
    return place;
}

void resetEntryNumber() __asm__("FUN_08f2b774");
int compareEntryIndices(const void *first, const void *second) __asm__("FUN_08f2c1f4");
int compareEntryNames(const void *first, const void *second) __asm__("FUN_08f2c218");

extern const char noText[] __asm__("s_099232ac");
extern const char coordFormat[] __asm__("s_099232b0");

static inline int isEqual(int first, int second)
{
    return first == second;
}

static inline int isDifferent(int first, int second)
{
    return first != second;
}

static inline int isSameLocation(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && (unsigned short)first.m_index == (unsigned short)second.m_index;
}

CLwtPoiResultEntry &CLwtPoiResultEntry::operator=(const CLwtPoiResultEntry &other)
{
    if (this != &other) {
        m_position = other.m_position;
        copyLitText(m_name, other.m_name, sizeof m_name);
        copyLitText(m_details, other.m_details, sizeof m_details);
        copyLitText(m_text, other.m_text, sizeof m_details);
        m_index = other.m_index;
        m_language = other.m_language;
        m_type = other.m_type;
        m_number = other.m_number;
        memcpy(&m_location, &other.m_location, 6);
        m_kind = other.m_kind;
        m_elementAmount = other.m_elementAmount;
        m_hasDetails = other.m_hasDetails;
        m_detailCountry = other.m_detailCountry;
        m_source = 0;
    }
    return *this;
}

CLwtPoiResultList::CLwtPoiResultList(CLwtPoiResultEntry *entries, CLwtPoiResultEntry **sorted, unsigned short capacity, unsigned short amount)
    : m_entries(entries), m_sorted(sorted), m_capacity(capacity), m_amount(amount), m_head(0), m_tail(0), m_iterator(0), m_isAllocated(0)
{
}

CLwtPoiResultList::~CLwtPoiResultList()
{
    if (m_isAllocated) {
        delete[] m_entries;
        delete[] m_sorted;
    }
    m_head = 0;
    m_tail = 0;
}

unsigned short CLwtPoiResultList::allocate(unsigned amount)
{
    if (!m_entries || m_capacity < amount) {
        delete[] m_entries;
        delete[] m_sorted;
        m_entries = new CLwtPoiResultEntry[amount];
        m_sorted = new CLwtPoiResultEntry *[amount];
        m_capacity = m_entries && m_sorted ? amount : 0;
        if (m_sorted) {
            for (unsigned short i = 0; i < m_capacity; i++)
                m_sorted[i] = m_entries;
            m_entries->set(lwtNoPosition, CISLitLocation(), noText, noText, 0, 0, 1, 0);
        }
    }
    return m_capacity;
}

void CLwtPoiResultList::clear()
{
    m_amount = 0;
    m_finishedAmount = 0;
    m_changeAmount = 0;
    m_openAmount = 0;
    m_last = m_entries;
    m_head = 0;
    m_tail = 0;
    resetEntryNumber();
}

CLwtPoiResultEntry *CLwtPoiResultList::getFree()
{
    CLwtPoiResultEntry *entry = 0;
    if (m_amount < m_capacity) {
        entry = m_entries + m_amount;
        new (entry) CLwtPoiResultEntry;
        m_amount++;
        m_changeAmount++;
        m_openAmount++;
    }
    return entry;
}

CLwtPoiResultEntry *CLwtPoiResultList::findPosition(unsigned index) const
{
    CLwtPoiResultEntry *position = m_head;
    for (CLwtPoiResultEntry *entry = m_head; entry && index > entry->m_index; entry = entry->m_next)
        position = entry;
    return position;
}

void CLwtPoiResultList::insert(CLwtPoiResultEntry *entry, CLwtPoiResultEntry *position)
{
    unsigned index = entry->m_index;
    if (!m_head) {
        m_tail = entry;
        m_head = entry;
    } else if (index <= m_head->m_index) {
        m_head->m_previous = entry;
        entry->m_next = m_head;
        m_head = entry;
    } else if (index >= m_tail->m_index) {
        m_tail->m_next = entry;
        entry->m_previous = m_tail;
        m_tail = entry;
    } else {
        if (!position)
            position = findPosition(index);
        CLwtPoiResultEntry *next = position->m_next;
        next->m_previous = entry;
        entry->m_next = next;
        position->m_next = entry;
        entry->m_previous = position;
    }
}

void CLwtPoiResultList::remove(CLwtPoiResultEntry *entry)
{
    if (entry == m_head) {
        if (entry->m_next)
            entry->m_next->m_previous = 0;
        m_head = m_head->m_next;
        entry->m_previous = 0;
        entry->m_next = 0;
    } else if (entry == m_tail) {
        if (entry->m_previous)
            entry->m_previous->m_next = 0;
        m_tail = m_tail->m_previous;
        entry->m_previous = 0;
        entry->m_next = 0;
    } else {
        CLwtPoiResultEntry *previous = entry->m_previous;
        previous->m_next = entry->m_next;
        entry->m_next->m_previous = previous;
    }
}

CLwtPoiResultEntry *CLwtPoiResultList::find(const CISLitLocation &location, int type, int number, const char *name)
{
    CLwtPoiResultEntry *entry = m_entries;
    unsigned short i = 0;
    if (name && *name) {
        for (; i < m_amount; i++, entry++) {
            if (compareLitText(name, entry->m_name) == 0)
                break;
        }
    } else {
        for (i = 0; i < m_amount; i++, entry++) {
            if (isSameLocation(entry->m_location, location))
                break;
        }
    }
    return i < m_amount ? entry : 0;
}

int CLwtPoiResultList::add(const CLwtPoiResultEntry &entry, int isReplacing)
{
    const char *name = isReplacing ? entry.m_name : 0;
    CLwtPoiResultEntry *found = find(entry.m_location, entry.m_type, entry.m_number, name);
    if (!found) {
        char text[128];
        int x, y;
        convertCoordinates(3, entry.m_position.m_x, entry.m_position.m_y, 5, &x, &y);
        sprintf(text, coordFormat, x, y);
        if (m_amount < m_capacity) {
            CLwtPoiResultEntry *slot = getFree();
            if (slot) {
                *slot = entry;
                insert(slot, 0);
            }
        } else if (entry.m_index < m_tail->m_index) {
            CLwtPoiResultEntry *pos = findPosition(entry.m_index);
            if (pos && m_tail) {
                CLwtPoiResultEntry *tail = m_tail;
                CLwtPoiResultEntry *prev = tail->m_previous;
                *tail = entry;
                if (pos != prev) {
                    prev->m_next = 0;
                    m_tail = prev;
                    insert(tail, pos);
                }
            }
        }
    } else if (isReplacing) {
        if (found->getIndex() > entry.getIndex()) {
            remove(found);
            *found = entry;
            insert(found, 0);
        }
    }
    return 1;
}

unsigned short CLwtPoiResultList::finish(unsigned maximum, int isNumbered)
{
    if (m_changeAmount || m_openAmount) {
        if (m_openAmount > 1)
            qsort(m_finishedAmount ? m_last + 1 : m_last, m_openAmount, sizeof(CLwtPoiResultEntry), compareEntryIndices);
        CLwtPoiResultEntry *entry = m_last;
        short amount = m_openAmount + (m_finishedAmount ? 1 : 0);
        for (short i = 0; i < amount; i++) {
            if (isEqual(m_finishedAmount, 0) | isDifferent(i, 0) && entry->m_index <= maximum) {
                m_finishedAmount++;
                m_last = entry;
                m_openAmount--;
                entry->load(m_iterator, isNumbered);
            }
            entry->m_previous = entry - 1;
            entry->m_next = entry + 1;
            m_tail = entry;
            entry++;
        }
        m_head = m_last;
        m_head->m_previous = 0;
        if (!m_tail)
            m_tail = m_head;
        m_tail->m_next = 0;
        m_changeAmount = 0;
    }
    return m_finishedAmount;
}

void CLwtPoiResultList::sort()
{
    for (unsigned short i = 0; i < m_amount; i++)
        m_sorted[i] = m_entries + i;
    if (m_amount > 1)
        qsort(m_sorted, m_amount, sizeof *m_sorted, compareEntryNames);
}

unsigned short CLwtPoiResultList::load(int isNumbered)
{
    CLwtPoiResultEntry *entry = m_finishedAmount ? m_last + 1 : m_last;
    if (m_openAmount > 1)
        qsort(entry, m_openAmount, sizeof(CLwtPoiResultEntry), compareEntryIndices);
    for (short i = 0; i < m_openAmount; i++, entry++)
        entry->load(m_iterator, isNumbered);
    sort();
    return m_amount;
}

void CLwtPoiResultList::keepSelected(unsigned maximum)
{
    CLwtPoiResultEntry *source = m_entries;
    CLwtPoiResultEntry *target = source;
    if (m_openAmount > 1)
        qsort(m_finishedAmount ? m_last + 1 : m_last, m_openAmount, sizeof(CLwtPoiResultEntry), compareEntryIndices);
    int amount = (unsigned short)m_finishedAmount;
    m_finishedAmount = 0;
    m_last = m_entries;
    for (; amount > 0; amount--, source++) {
        if (source->m_isSelected) {
            *target = *source;
            m_finishedAmount++;
            m_last = target;
            target++;
        }
    }
    if ((unsigned short)m_finishedAmount != 0) {
        m_head = m_last;
        m_tail = m_last;
    } else {
        m_head = 0;
        m_tail = 0;
    }
    amount = m_openAmount;
    m_openAmount = 0;
    for (; amount > 0; amount--, source++) {
        if (source->m_isSelected) {
            *target = *source;
            target->m_next = target + 1;
            target->m_previous = target - 1;
            if (!m_head)
                m_head = target;
            m_openAmount++;
            m_tail = target;
            target++;
        }
    }
    if (m_head) {
        m_head->m_previous = 0;
        m_tail->m_next = 0;
    }
    m_amount = m_finishedAmount + m_openAmount;
}

void CLwtPoiResultList::keepSelectedOnly(int isSorting)
{
    m_head = 0;
    CLwtPoiResultEntry *source = m_entries;
    CLwtPoiResultEntry *target = source;
    unsigned short amount = 0;
    for (unsigned short i = 0; i < m_amount; i++, source++) {
        if (source->m_isSelected) {
            *target = *source;
            amount++;
            m_head = target;
            target++;
        }
    }
    m_amount = amount;
    m_finishedAmount = amount;
    m_openAmount = 0;
    if (m_head) {
        m_tail = m_head;
        m_last = m_head;
        m_head->m_previous = 0;
        m_head->m_next = 0;
        if (isSorting)
            sort();
    } else {
        m_head = 0;
        m_tail = 0;
        m_last = m_entries;
    }
}

int compareEntryNames(const void *first, const void *second)
{
    CISLitDecodeTree *tree = getLwtLitAccess()->getTree();
    if (tree)
        return tree->compare((const unsigned char *)(*(const CLwtPoiResultEntry *const *)first)->m_name, (const unsigned char *)(*(const CLwtPoiResultEntry *const *)second)->m_name, -1);
    return compareLitText((*(const CLwtPoiResultEntry *const *)first)->m_name, (*(const CLwtPoiResultEntry *const *)second)->m_name);
}

short CLwtPoiEntryIterator::findLast(const char *name, short position, int isSorted, int isExact)
{
    start(position, 1, isSorted);
    if (isExact) {
        CLwtPoiResultEntry *entry;
        while ((entry = getNext()) && compareLitText(entry->m_name, name) == 0)
            position++;
    } else {
        unsigned short size = strlen(name);
        CLwtPoiResultEntry *entry;
        while ((entry = getNext()) && compareLitText(entry->m_name, name, size) == 0)
            position++;
    }
    position--;
    return position;
}

short CLwtPoiResultList::findLast(const char *name, short position, int isSorted)
{
    CLwtPoiEntryIterator iterator(m_entries, m_sorted, m_amount);
    return iterator.findLast(name, position + 1, isSorted, isSorted ^ 1);
}

int CLwtPoiResultList::isFull() const
{
    return m_amount == m_capacity;
}
