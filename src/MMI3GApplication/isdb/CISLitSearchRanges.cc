/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: atoi=0x0804c9d8 strncpy=0x0804b1ac _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitSearch.h"
#include "CISLitHouseNumber.h"

extern "C" int atoi(const char *text);
extern "C" unsigned strlen(const char *text);
extern "C" char *strncpy(char *target, const char *source, unsigned size);
extern const short *_Ctype __asm__("d_09a610f0");

static inline int isDigit(int character) { return _Ctype[character] & 32; }
static inline int isUnset(const CISLitLocation &location) { return location.m_block < 0; }
static inline int isSet(const CISLitLocation &location) { return location.m_block >= 0; }
static inline int isMissing(int value) { return value == 0; }
static inline int isMissing(const void *data) { return data == 0; }
static inline int isBefore(const CISLitLocation &first, const CISLitLocation &second)
{
    if (first.m_block == second.m_block)
        return (unsigned short)first.m_index < (unsigned short)second.m_index;
    return first.m_block < second.m_block;
}

void CISLitSearch::collectRanges()
{
    m_buffer.initialise();
    for (CISLitDatabaseIterator *iterator = getFirstRange(&m_iterator); iterator; iterator = getNextRange(&m_iterator)) {
        if (iterator->hasRanges()) {
            const char *side;
            unsigned type;
            int low;
            int high;
            if (iterator->getFirstRange(&type, &low, &high, &side)) {
                do {
                    m_buffer.add(type, parseLitDirection(side), low, high, iterator->getLocation());
                } while (iterator->getNextRange(&type, &low, &high, &side));
            }
        }
    }
    m_buffer.sort();
    m_firstIndex = m_lastIndex = m_buffer.getAmount();
}

void CISLitSearch::setNumber(const char *text, CISLitSearchEntry *entry)
{
    if (!text || !*text) {
        entry->m_filter = 0;
        return;
    }
    entry->m_filter = 1;
    m_number = atoi(text);
    while (isDigit(*text) || *text == '.')
        text++;
    strncpy(m_suffix, text, 3);
    m_suffix[3] = 0;
}

int CISLitSearch::getState(const CISLitLocation *const location) const
{
    const CISLitSearchEntry &entry = getCurrent();
    if (entry.m_type == CISLitSearchEntry::TypeName)
        return 1;
    int state = 0;
    if (!::isUnset(entry.m_first) || !::isUnset(entry.m_location)) {
        if (!::isUnset(entry.m_last)) {
            if (isBefore(entry.m_location, *location)) {
                if (isBefore(entry.m_last, *location) <= 0)
                    state = 1;
            }
        }
    }
    return state;
}

CISLitLocation CISLitSearch::getSideLocation(int side)
{
    int number = atoi(getCurrent().m_text);
    for (CISLitDatabaseIterator *iterator = getFirstRange(&m_iterator); iterator; iterator = getNextRange(&m_iterator)) {
        if (iterator->getSides(number) & (1 << side))
            return iterator->getLocation();
    }
    return CISLitLocation();
}
