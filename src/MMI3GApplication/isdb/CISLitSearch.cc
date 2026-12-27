/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN16CISLitSearchListC1Ev=0x08cd1484 _ZN22CISLitDatabaseIteratorD1Ev=0x0822c41c _ZN12CISLitBufferD1Ev=0x08cdb820 _ZN17CISLitIndexBufferD1Ev=0x08cdbef8 _ZN12CISLitSearchD1Ev=0x08cd1734 _ZdlPv=0x0807e414 atoi=0x0804c9d8 strlen=0x0804cc08 _ZN14CISLitLocationC1Eit=0x08c9e3b0 strcpy=0x08048cd0 */
#include "CISLitSearch.h"

extern "C" int atoi(const char *text);
extern const char s_noText[] __asm__("s_09827b08");
extern const char s_noName[] __asm__("s_09827a80");

static inline int isEqual(int first, int second) { return first == second; }
static inline int isGreater(int first, int second) { return first > second; }
static inline int isDifferent(int first, int second) { return first != second; }
static inline int isUnset(CISLitLocation location) { return location.m_block < 0; }
static inline bool isSet(CISLitLocation location) { return location.m_block >= 0; }
static inline int isNegative(int number) { return number < 0; }

const char *CISLitSearch::getName()
{
    if (m_iterator.getRecordType() == CISLitIterator::RecordFirstText || m_iterator.getRecordType() == CISLitIterator::RecordLastText)
        return m_iterator.getName();
    return s_noName;
}

int CISLitSearch::findParent(int index, int type) const
{
    int position = index;
    while (position >= 0 && m_entries[position].m_type != type)
        position = m_entries[position].m_parent;
    return position;
}

void CISLitSearch::setCurrent(int index)
{
    if (index < 0)
        return;
    m_current = index;
    CISLitSearchEntry &entry = m_entries[index];
    int link = entry.m_link;
    if (link < 0)
        return;
    CISLitSearchEntry &parent = m_entries[link];
    if (parent.m_link >= 0)
        return;
    parent.m_link = index;
    entry.m_link = -1;
    for (int i = 0; i < parent.m_childAmount; i++) {
        int child = parent.m_children[i];
        if (child >= 0 && m_entries[child].m_parent == link) {
            for (int j = 0; j < entry.m_childAmount; j++) {
                if (entry.m_children[j] == child)
                    m_entries[child].m_parent = index;
            }
        }
    }
}

CISLitDatabaseIterator *CISLitSearch::getNextRange(CISLitDatabaseIterator *iterator)
{
    if (m_rangeAmount <= 0 || iterator->m_recordType != CISLitIterator::RecordFirstRange)
        return 0;
    m_rangeAmount--;
    if (iterator->hasIndex()) {
        if (!iterator->parseNext(0, 0))
            return 0;
        CISLitLocation location = iterator->m_elementStart;
        if (m_rangeIterator.position(&location, 0, 0) != 1)
            return 0;
    } else {
        m_block = -1;
        if (!m_rangeIterator.next())
            return 0;
    }
    return &m_rangeIterator;
}

CISLitSearchEntry *CISLitSearch::addEntry(int parent, const CISLitLocation &location, int type, int kind)
{
    int index = m_amount;
    if (index + 1 > EntryAmount - 1)
        return 0;
    m_amount = index + 1;
    CISLitSearchEntry *entry = &m_entries[index];
    entry->reset();
    entry->m_type = type;
    entry->m_kind = kind;
    entry->m_location = location;
    entry->m_parent = parent;
    entry->m_origin = parent;
    if (parent >= 0) {
        CISLitSearchEntry *owner = &m_entries[parent];
        if (owner->m_childAmount <= CISLitSearchEntry::ChildAmount - 1)
            owner->m_children[owner->m_childAmount++] = index;
    }
    return entry;
}

int CISLitSearch::addLocation()
{
    CISLitSearchEntry &entry = m_entries[m_current];
    entry.m_area = *m_targetIterator.getTileArea();
    addEntry(m_current, m_targetIterator.getLocation(), CISLitSearchEntry::TypeLocation, 0);
    return 1;
}

void CISLitSearch::copyChildren(int index)
{
    if (isEqual(index, m_current) | isNegative(index))
        return;
    CISLitSearchEntry *source = &m_entries[m_current];
    CISLitSearchEntry *target = &m_entries[index];
    target->m_link = m_current;
    target->m_childAmount = source->m_childAmount;
    for (int i = 0; i < source->m_childAmount; i++)
        target->m_children[i] = source->m_children[i];
}

void CISLitSearch::openNext()
{
    if (m_amount > m_current + 1)
        open(&m_current, 0);
}

int CISLitSearch::findChild(int index, int type) const
{
    if (index < 0) {
        if (m_amount > 0 && m_entries[0].m_type == type)
            return 0;
        return -1;
    }
    const CISLitSearchEntry &entry = m_entries[index];
    for (int i = 0; i < entry.m_childAmount; i++) {
        int child = entry.m_children[i];
        if (child > 0 && m_entries[child].m_type == type)
            return child;
    }
    return -1;
}

const char *CISLitSearch::getRecordText(CISLitDatabaseIterator *iterator)
{
    const char *text;
    if (iterator->getRecordType() == CISLitIterator::RecordNested) {
        CISLitLocation location = iterator->m_nestedStart;
        text = getText(&location);
        if (!text)
            text = s_noText;
    } else {
        text = iterator->getDisplayText();
        if (!text)
            text = s_noText;
    }
    return text;
}

int CISLitSearch::selectValue(int type, int value)
{
    int child = findChild(m_current, type);
    if (child < 0)
        return 0;
    if (m_entries[child].m_value != value)
        return 0;
    setCurrent(child);
    return 1;
}

int CISLitSearch::selectText(int type, const char *text)
{
    int child = findChild(m_current, type);
    if (child < 0)
        return 0;
    CISLitSearchEntry &entry = m_entries[child];
    if (compareLitText(entry.m_text, text) != 0)
        return 0;
    if (entry.m_link >= 0)
        return 0;
    setCurrent(child);
    return 1;
}

static inline int isPresent(const void *data) { return data != 0; }
static inline int isPositive(unsigned size) { return size != 0; }

const char *CISLitSearch::getTexts(CISLitDatabaseIterator *iterator, unsigned size, char *text)
{
    const char *result = iterator->getDisplayText();
    if (isPositive(size) & isPresent(text)) {
        if (!result || !iterator->getRawText(size, text))
            text[0] = 0;
    }
    return result;
}

int CISLitSearch::findAncestorChild(int index) const
{
    int last = -1;
    int count = 100;
    int position = m_current;
    while (isDifferent(position, index) & isGreater(count, 0)) {
        if (position < 0)
            return -1;
        last = position;
        count--;
        position = m_entries[position].m_parent;
    }
    return last;
}

int CISLitSearch::openTarget(CISLitLocation location)
{
    positionTarget(&location);
    return readTarget();
}

int CISLitSearch::isStreetSearch() const
{
    int type = m_entries[m_current].m_type;
    return type == CISLitSearchEntry::TypeStreet && m_isStreet;
}

int CISLitSearch::isAccepted(CISLitIterator *iterator)
{
    const CISLitSearchEntry &entry = m_entries[m_current];
    switch (entry.m_filter) {
    case 0:
        return 1;
    case 1:
        return iterator->containsNumber((const CISLitLocationList *)&m_list, m_number, m_suffix);
    case 2:
        return iterator->containsLocation((const CISLitLocationList *)&m_list, m_number);
    }
    return 1;
}

int CISLitSearch::isRootOpen() const
{
    const CISLitSearchEntry &entry = m_entries[m_current];
    if (entry.m_kind == CISLitSearchEntry::KindRoot && entry.m_filter)
        return 1;
    return 0;
}

int CISLitSearch::hasNext() const
{
    const CISLitSearchEntry &entry = m_entries[m_current];
    return entry.m_state && (m_textIndex <= 0 || entry.m_filter);
}

int CISLitSearch::isDirectory() const
{
    return m_iterator.hasIndex() && m_iterator.m_recordType != 50 && !m_iterator.m_textAmount;
}

int CISLitSearch::hasNames(const CISLitLocation *location)
{
    int isFound = 0;
    if (m_targetIterator.position(location, 0, 0) && m_targetIterator.getRecordType() == CISLitIterator::RecordFirstText && openName(1, 0))
        isFound = 1;
    return isFound;
}

CISLitSearchList::CISLitSearchList()
{
    resetLitList((CISLitLocationList *)this);
}

CISLitSearch::~CISLitSearch()
{
    delete m_tree;
    m_database = 0;
}

extern "C" char *strcpy(char *target, const char *source);
extern "C" unsigned strlen(const char *text);

static inline bool isCrossingRecord(const CISLitIterator &iterator)
{
    bool isFound = false;
    if (iterator.getRecordType() == CISLitIterator::RecordCrossing || iterator.getRecordType() == CISLitIterator::RecordNested ||
        iterator.getRecordType() == CISLitIterator::RecordCrossingEnd)
        isFound = true;
    return isFound;
}

int CISLitSearch::addDetails()
{
    if (m_targetIterator.m_recordType != 2)
        return 0;
    CISLitSearchEntry &entry = m_entries[m_current];
    entry.m_area = *m_targetIterator.getTileArea();
    entry.m_firstValue = (unsigned short)m_targetIterator.m_flagsStreet;
    CISLitLocation location = m_targetIterator.getLocation();
    if (isUnset(m_targetIterator.getFirstTarget()) != 1) {
        CISLitLocation target = m_targetIterator.getFirstTarget();
        CISLitSearchEntry *added = addEntry(m_current, target, 4, 1);
        if (added) {
            CISLitLocation first = m_targetIterator.getTargetText();
            added->m_first = first;
            CISLitLocation last = m_targetIterator.getFirstChild();
            added->m_last = last;
        }
    }
    if (isUnset(m_targetIterator.getLastStreet()) != 1) {
        CISLitLocation city = m_targetIterator.getLastStreet();
        CISLitSearchEntry *added = addEntry(m_current, city, 21, 1);
        if (added) {
            CISLitLocation first = m_targetIterator.getFirstCity();
            added->m_first = first;
            CISLitLocation last = m_targetIterator.getLastCity();
            added->m_last = last;
        }
    }
    if (m_targetIterator.m_index.m_text > 0)
        addEntry(m_current, location, 11, 5);
    if (isUnset(m_targetIterator.getLastChild()) != 1) {
        CISLitLocation child = m_targetIterator.getLastChild();
        addEntry(m_current, child, 3, 1);
    }
    if (isUnset(m_targetIterator.getFirstPoi()) != 1) {
        CISLitLocation poi = m_targetIterator.getFirstPoi();
        CISLitSearchEntry *added = addEntry(m_current, poi, 7, 1);
        if (added) {
            if (m_flags >> 11 & 1) {
                added->m_first.reset();
                added->m_last = m_nextLocation;
            } else {
                CISLitLocation first = m_targetIterator.getLastPoi();
                added->m_first = first;
                CISLitLocation last = m_targetIterator.getFirstStreet();
                added->m_last = last;
            }
        }
    }
    if (isUnset(m_targetIterator.getState()) != 1) {
        CISLitLocation state = m_targetIterator.getState();
        addEntry(m_current, state, 16, 5);
    }
    return 1;
}

unsigned CISLitSearch::getSides()
{
    int number = atoi(m_entries[m_current].m_text);
    unsigned sides = 0;
    for (CISLitDatabaseIterator *iterator = getFirstRange(&m_iterator); iterator; iterator = getNextRange(&m_iterator))
        sides |= iterator->getSides(number);
    return sides;
}

extern "C" unsigned strlen(const char *text);
static inline int isMissing(int value) { return value == 0; }
static inline int isMissing(const void *data) { return data == 0; }

int CISLitSearch::getRangeTexts(char *text, int size)
{
    if (isMissing(text) | isMissing(size))
        return 0;
    if (m_iterator.m_recordType == CISLitIterator::RecordFirstRange) {
        char *position = text;
        for (CISLitDatabaseIterator *iterator = getFirstRange(&m_iterator); iterator; iterator = getNextRange(&m_iterator)) {
            if (position + 10 > text + size)
                return 0;
            if (position != text)
                *position++ = ';';
            if (iterator->getRangeText(position, text + size - position))
                position += strlen(position);
        }
        *position = 0;
        return 1;
    }
    if (m_iterator.isRange() || m_iterator.m_recordType == 16 || m_iterator.m_recordType == 5)
        return m_iterator.getRangeText(text, size);
    *text = 0;
    return 0;
}

static inline bool openRange(CISLitDatabaseIterator &iterator, const CISLitLocation &location) { return iterator.position(&location, 0, 0) == 1; }

CISLitDatabaseIterator *CISLitSearch::getFirstRange(CISLitDatabaseIterator *iterator)
{
    if (iterator->m_recordType == CISLitIterator::RecordFirstRange) {
        m_rangeAmount = iterator->m_side;
        if (iterator->hasIndex()) {
            iterator->rewind();
        } else {
            if (isUnset(iterator->m_elementStart) != 1) {
                CISLitLocation location = iterator->m_elementStart;
                if (!openRange(m_rangeIterator, location))
                    return 0;
                if (!m_rangeIterator.isRange())
                    return 0;
                m_rangeAmount--;
                return &m_rangeIterator;
            }
            m_rangeIterator = *iterator;
            m_block = -1;
        }
        return getNextRange(iterator);
    }
    if (iterator->isRange() || iterator->m_recordType == 16 || iterator->m_recordType == 5) {
        m_rangeAmount = 0;
        return iterator;
    }
    m_rangeAmount = 0;
    return 0;
}

void CISLitSearchEntry::reset()
{
    m_origin = -1;
    m_link = -1;
    m_isHidden = 0;
    m_value = 0;
    m_firstValue = 0;
    m_text[0] = 0;
    m_lastValue = 0;
    m_childAmount = 0;
    m_children[0] = -1;
    m_filter = 0;
    m_amount = 0;
    m_position = 0;
    m_total = 0;
    m_isRestricted = 0;
    m_isFinished = 0;
    m_state = 0;
    m_children[1] = -1;
    m_parent = -1;
    m_type = 0;
    m_kind = 0;
    m_children[2] = -1;
    m_area.reset();
    m_location.reset();
    m_first.reset();
    m_last.reset();
    m_target.reset();
    m_previous.reset();
}

static inline int isSameLocation(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && (unsigned short)first.m_index == (unsigned short)second.m_index;
}

int CISLitSearch::findCrossing(const CISLitLocation *location, int isDistrict, int index, char *text)
{
    CISLitLocation target(0, 0);
    if (positionTarget(&target) != 1)
        return 0;
    m_targetIterator.rewind();
    for (int i = 0; i <= index; i++)
        if (!m_targetIterator.parseNext(0, 0))
            return 0;
    CISLitLocation start = m_targetIterator.getElementStart();
    if (isDistrict)
        start = m_targetIterator.getDistrict();
    if (!m_targetIterator.position(&start, 0, 0))
        return 0;
    int result = 0;
    do {
        if (!m_targetIterator.isCrossing())
            break;
        if (m_targetIterator.m_recordType == CISLitIterator::RecordCrossing) {
            m_targetIterator.rewind();
            while (m_targetIterator.parseNext(0, 0)) {
                CISLitLocation element = m_targetIterator.getElementStart();
                if (isSameLocation(element, *location)) {
                    if (text)
                        strcpy(text, m_targetIterator.getDisplayText());
                    result = 1;
                    break;
                }
            }
        }
    } while (!result && m_targetIterator.next() && m_targetIterator.isCrossing() && m_targetIterator.m_textAmount == 0);
    return result;
}
