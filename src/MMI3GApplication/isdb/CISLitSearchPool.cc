/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fno-builtin -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 strlen=0x0804cc08 __ashldi3=0x08048cec strcpy=0x08048cd0 _ZN17CISLitSearchMatchC1Ev=0x08301d88 _ZN16CISLitSearchPoolC1EP14CISLitDatabase=0x08ccb574 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN14CISLitLocationC1Eit=0x08c9e3b0 _ZN12CISLitSearchD1Ev=0x08cd1734 _ZN16CISLitSearchSlotC1EP14CISLitDatabase=0x08ccd97c */
#include "CISLitSearchPool.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" unsigned strlen(const char *text);
extern "C" char *strcpy(char *target, const char *source);
extern const char s_noName[] __asm__("s_09827a80");
extern const char s_comma[] __asm__("s_09827a84");
extern const char s_noPrefix[] __asm__("s_09827aa0");

void CISLitSearchSlot::open(const char *name)
{
    m_reserved[0] = 0;
    m_isUsed = 1;
    m_isActive = 1;
    m_isKept = 0;
    m_prefix[0] = 0;
    strcpy(m_name, name ? name : s_noPrefix);
    m_first.reset();
    m_last.reset();
}

CISLitSearchPool::CISLitSearchPool(CISLitDatabase *database)
{
    m_database = database;
    for (int i = 0; i < SlotAmount; i++)
        m_slots[i] = 0;
    strcpy(m_separator, s_comma);
}

void CISLitSearchPool::clear()
{
    for (int i = 0; i < SlotAmount; i++)
        delete m_slots[i];
    m_database = 0;
}

CISLitSearchSlot *CISLitSearchPool::openSlot(const char *name)
{
    int i;
    for (i = 0; i < SlotAmount && m_slots[i]; i++) {
        if (m_slots[i] && !m_slots[i]->m_isUsed) {
            m_slots[i]->open(name);
            return m_slots[i];
        }
    }
    if (i < SlotAmount) {
        m_slots[i] = new CISLitSearchSlot(m_database);
        m_slots[i]->open(name);
        return m_slots[i];
    }
    return 0;
}

CISLitSearchSlot *CISLitSearchPool::getActive() const
{
    CISLitSearchSlot *active = 0;
    for (int i = 0; i < SlotAmount && m_slots[i] && m_slots[i]->m_isUsed; i++) {
        if (m_slots[i]->m_isActive) {
            if (active)
                return 0;
            active = m_slots[i];
        }
    }
    return active;
}

int CISLitSearchPool::getResultAmount() const
{
    CISLitSearchSlot *active = getActive();
    if (active)
        return active->m_search.m_lastIndex;
    int amount = 0;
    for (int i = 0; i < SlotAmount && m_slots[i] && m_slots[i]->m_isUsed; i++) {
        if (m_slots[i]->m_isActive)
            amount += m_slots[i]->m_reserved[1];
    }
    return amount;
}

int CISLitSearchPool::isRootOpen() const
{
    for (int i = 0; i < SlotAmount && m_slots[i] && m_slots[i]->m_isUsed; i++) {
        if (m_slots[i]->m_isActive && m_slots[i]->m_search.isRootOpen())
            return 1;
    }
    return 0;
}

CISLitDecodeTree *CISLitSearchPool::getTree() const
{
    CISLitSearchSlot *active = getActive();
    return active ? active->m_search.m_tree : 0;
}

int CISLitSearchPool::findOne(int index, int isExact, const char *text, void *results, int *isMore, void *context)
{
    return find(index, index, isExact, text, results, isMore, 0, context) == 1;
}

CISLitDatabaseIterator *CISLitSearchPool::openIterator()
{
    CISLitSearchSlot *slot = m_slots[0];
    if (!slot)
        slot = openSlot(s_noName);
    return slot ? &slot->m_search.m_textIterator : 0;
}

int CISLitSearchPool::getLowestValue(CISLitDatabaseIterator *iterator)
{
    if (!iterator) {
        iterator = openIterator();
        if (!iterator)
            return 0;
    }
    CISLitLocation location(0, 0);
    if (iterator->position(&location, 0, 0) == 1)
        return iterator->m_lowestValue;
    return 0;
}

int CISLitSearchPool::getHighestValue(CISLitDatabaseIterator *iterator)
{
    if (!iterator) {
        iterator = openIterator();
        if (!iterator)
            return 0;
    }
    CISLitLocation location(0, 0);
    if (iterator->position(&location, 0, 0) == 1)
        return iterator->m_highestValue;
    return 0;
}

long long CISLitSearchPool::getCategoryFlags(CISLitDatabaseIterator *iterator)
{
    long long flags = 2;
    if (!iterator) {
        iterator = openIterator();
        if (!iterator)
            return 0;
    }
    CISLitLocation location(0, 0);
    if (iterator->position(&location, 0, 0) != 1)
        return 0;
    if ((unsigned)iterator->m_lowestValue >> 7 & 1)
        flags = 3;
    if ((unsigned)iterator->m_state1.m_block >> 31 != 1)
        flags |= 128;
    return flags;
}

static inline bool positionAtCategories(CISLitDatabaseIterator *iterator, const CISLitLocation *location)
{
    bool isFound = false;
    if (iterator->position(location, 0, 0)) {
        if (iterator->m_recordType == CISLitIterator::RecordCategories)
            isFound = 1;
    }
    return isFound;
}

int CISLitSearchPool::getCategoryLevel(int category, int *tile, int *level, int *size, CISLitDatabaseIterator *iterator)
{
    *tile = 0;
    *level = 0;
    *size = 0;
    if (!iterator) {
        iterator = openIterator();
        if (!iterator)
            return 0;
    }
    CISLitLocation location = iterator->m_country;
    if (location.m_block < 0)
        return 0;
    if (!positionAtCategories(iterator, &location))
        return 0;
    for (int i = 0; i < (int)iterator->m_poiAmount; i++) {
        if (!iterator->parseNext(0, 0))
            return 0;
        if (iterator->m_elementIndex == category) {
            if (!iterator->m_lastTile)
                return 0;
            *tile = iterator->m_lastTile;
            *level = iterator->m_tileLevel;
            *size = iterator->m_tileSize;
            return 1;
        }
    }
    return 0;
}

int CISLitSearchPool::getCategories(int type, int maximum, int *categories, CISLitDatabaseIterator *iterator)
{
    if (!iterator) {
        iterator = openIterator();
        if (!iterator)
            return -1;
    }
    if (!iterator->seek(0, 0, 0, 0))
        return -1;
    CISLitLocation location = iterator->m_country;
    if (location.m_block < 0)
        return -1;
    if (!positionAtCategories(iterator, &location) || !categories)
        return -1;
    int amount = 0;
    for (int i = 0; i < (int)iterator->m_poiAmount; i++) {
        if (!iterator->parseNext(0, 0))
            return -1;
        for (int j = 0; j < iterator->m_categoryTypeAmount; j++) {
            if (iterator->m_categoryTypes[j] == type) {
                if (amount < maximum)
                    categories[amount] = iterator->m_elementIndex;
                amount++;
                break;
            }
        }
    }
    return amount;
}

static inline int isFull(int amount, int maximum)
{
    return amount >= maximum;
}

int CISLitSearchPool::getCategoryTypes(int maximum, int *types, CISLitDatabaseIterator *iterator)
{
    if (!iterator) {
        iterator = openIterator();
        if (!iterator)
            return -1;
    }
    if (!iterator->seek(0, 0, 0, 0))
        return -1;
    CISLitLocation location = iterator->m_country;
    if (location.m_block < 0)
        return -1;
    if (!positionAtCategories(iterator, &location) || !types)
        return -1;
    int amount = 0;
    for (int i = 0; i < (int)iterator->m_poiAmount && !isFull(amount, maximum); i++) {
        if (!iterator->parseNext(0, 0))
            return -1;
        for (int j = 0; j < iterator->m_categoryTypeAmount && !isFull(amount, maximum); j++) {
            int type = iterator->m_categoryTypes[j];
            int k = 0;
            while (k < amount && types[k] != type)
                k++;
            if (k >= amount)
                types[amount++] = type;
        }
    }
    return amount;
}

static inline int readShort(const unsigned char *data)
{
    return (data[0] << 8) + data[1];
}

static inline int positionAtAliases(CISLitDatabaseIterator *iterator)
{
    if (CISLitSearch::isUnset(iterator->m_city))
        return 0;
    CISLitLocation location = iterator->m_city;
    return iterator->position(&location, 0, 0);
}

const char *CISLitSearchPool::openAlias(int alias, int value, CISLitDatabaseIterator *iterator)
{
    if (!iterator) {
        iterator = openIterator();
        if (!iterator)
            return 0;
    }
    if (!iterator->seek(0, 0, 0, 0) || iterator->m_recordType != RecordRoot)
        return 0;
    int amount = iterator->getNameLength();
    if (amount <= 0 || !positionAtAliases(iterator))
        return 0;
    CISLitLocation target;
    while (amount > 0) {
        if (iterator->m_firstTile == AliasTable) {
            const char *text = iterator->m_blockHeader.m_text;
            const unsigned char *data = (const unsigned char *)text + (unsigned short)iterator->m_flagsPoi;
            if (data && readShort(data + 4) == alias) {
                target.m_block = readShort(data);
                target.m_index = readShort(data + 2);
                break;
            }
        }
        amount--;
        if (!iterator->next())
            return 0;
    }
    if (amount <= 0 || target.m_block < 0)
        return 0;
    CISLitSearchSlot *slot = openSlot(s_noName);
    if (!slot)
        return 0;
    CISLitSearch *search = &slot->m_search;
    search->restart(value);
    int child = search->findChild(search->m_current, 2);
    if (child < 0)
        return 0;
    if (!search->openEntry(child, 1))
        return 0;
    CISLitLocation first;
    CISLitLocation last;
    int i = 0;
    const char *text = search->readText(i, &first, &last, 0, 0, 0);
    while (text) {
        if (target.m_block == (unsigned short)first.m_block && (unsigned short)target.m_index == (unsigned short)first.m_index)
            return text;
        i++;
        text = search->readText(i, &first, &last, 0, 0, 0);
    }
    return 0;
}

static inline int isMissing(const void *data) { return data == 0; }

static inline const char *getText(const CISLitColumns *columns)
{
    return (const char *)(columns->m_type * sizeof(CISLitColumnText) + (unsigned)columns->m_columns);
}

static inline int isLess(int first, int second) { return first < second; }

static inline int isAbove(int value, int limit) { return value > limit; }

int CISLitSearchPool::getNextCharacters(const CISLitColumns *columns, int hasSeparator, short *characters, int maximum, int isComplete)
{
    int isPossible[256];
    unsigned short others[256];
    if (isAbove(columns->m_type, 33) | isMissing(characters))
        return 0;
    memset(isPossible, 0, sizeof(isPossible));
    others[0] = 0;
    int otherAmount = 0;
    int length = strlen(getText(columns));
    int i;
    for (i = 0; i < SlotAmount && m_slots[i] && m_slots[i]->m_isUsed; i++) {
        if (m_slots[i]->m_isActive) {
            if ((int)strlen(m_slots[i]->m_prefix) > length) {
                isPossible[(unsigned char)m_slots[i]->m_prefix[length]] = 1;
            } else {
                int amount = m_slots[i]->m_search.getNextCharacters(characters, maximum, isComplete);
                for (int j = 0; j < amount; j++) {
                    unsigned character = (unsigned short)characters[j];
                    if (!character) {
                        if (hasSeparator) {
                            CISLitLocation first;
                            CISLitLocation last;
                            if (m_slots[i]->m_search.readText(0, &first, &last, 0, 0, 0)) {
                                if (m_slots[i]->m_search.getState(&first))
                                    character = (unsigned short)m_separator[0];
                            }
                        }
                    }
                    if (character <= 255) {
                        isPossible[character] = 1;
                    } else {
                        int k = 0;
                        while (k < otherAmount && others[k] != character)
                            k++;
                        if (k == otherAmount) {
                            if (otherAmount <= 255)
                                others[otherAmount++] = character;
                        }
                    }
                }
            }
        }
    }
    int amount = 0;
    for (i = 0; i <= 255; i++) {
        if (isPossible[i]) {
            if (amount >= maximum)
                break;
            characters[amount++] = i;
        }
    }
    for (i = 0; isLess(i, otherAmount) & isLess(amount, maximum); i++)
        characters[amount++] = others[i];
    return amount;
}

int CISLitSearchPool::openResult(int index, CISLitColumns *columns, unsigned long long *types, int isChildOpen, int isComplete)
{
    *types = 0;
    int first = 0;
    int isText = columns->isText();
    CISLitSearchMatch match;
    if (!findOne(isText ? first : index, columns->isSorted(), 0, &match, 0, 0))
        return 0;
    CISLitSearchSlot *slot = match.m_slot;
    CISLitSearch *search = &slot->m_search;
    int isFound = search->search(isText ? index : match.m_index, isComplete) && fillColumns(match.m_slot, columns, isComplete);
    if (isFound) {
        CISLitSearchEntry entry = search->getCurrent();
        if (entry.m_total) {
            for (int i = 0; i < entry.m_childAmount; i++) {
                int type = search->getEntry(entry.m_children[i])->m_type;
                for (int column = columns->m_type + 1; column <= 35; column++) {
                    if (columns->getSearchType(column) == type) {
                        *types |= 1ULL << column;
                        break;
                    }
                }
            }
        }
    }
    if (isFound) {
        if (isChildOpen) {
            CISLitSearchEntry entry = search->getCurrent();
            if (entry.m_total && entry.m_childAmount > 0) {
                isFound = search->openEntry(entry.m_children[0], 1);
                if (isFound) {
                    match.m_slot->m_reserved[1] = search->m_lastIndex;
                    for (int column = columns->m_type + 1; column <= 35; column++) {
                        if (columns->getSearchType(column) == search->getType()) {
                            columns->m_type = column;
                            break;
                        }
                    }
                    readColumns(match.m_slot, columns);
                }
            }
        }
    }
    return isFound;
}
