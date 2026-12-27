/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 sprintf=0x0804bf58 __sdivsi3_i4=0x08048e3c strchr=0x0804ce00 atoi=0x0804c9d8 strcpy=0x08048cd0 qsort=0x08049718 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitDecodeTree.h"
#include "CISLitHouseNumber.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" int sprintf(char *text, const char *format, ...);
extern "C" char *strcpy(char *target, const char *source);
extern "C" char *strchr(const char *text, int character);
extern "C" int atoi(const char *text);
extern "C" void qsort(void *data, unsigned amount, unsigned size, int (*compare)(const void *, const void *));
extern const short *_Ctype __asm__("d_09a610f0");
extern const char s_number[] __asm__("s_09827b28");
extern const char s_numberSteps[] __asm__("s_09827b30");
extern const char s_numberRange[] __asm__("s_09827b3c");
extern const char s_noNumber[] __asm__("s_09827b48");

enum { CharacterDigit = 0x20 };

static inline int isDigit(char character) { return _Ctype[character] & CharacterDigit; }

static inline int isMissing(const void *data) { return data == 0; }

static inline int isGreater(int first, int second) { return first > second; }

inline int CISLitBuffer::allocate(int size)
{
    if (m_data && m_size >= size)
        return 1;
    delete[] m_data;
    m_size = 0;
    m_data = new CISLitNumberEntry[size];
    if (!m_data)
        return 0;
    m_size = size;
    return 1;
}

int CISLitBuffer::initialise()
{
    m_position = 0;
    return allocate(FirstSize);
}

void CISLitBuffer::add(unsigned type, int side, int low, int high, const CISLitLocation &location)
{
    if (m_position >= m_size) {
        CISLitNumberEntry *data = new CISLitNumberEntry[m_size * 2];
        if (!data)
            return;
        if (m_data) {
            for (int i = 0; i < m_size; i++)
                memcpy(&data[i], &m_data[i], sizeof(CISLitNumberEntry));
            delete[] m_data;
        }
        m_data = data;
        m_size *= 2;
        if (m_position >= m_size)
            return;
    }
    if (m_data) {
        m_data[m_position].m_type = type;
        m_data[m_position].m_side = side;
        m_data[m_position].m_low = low;
        m_data[m_position].m_high = high;
        m_data[m_position].m_location = location;
        m_position++;
    }
}

void CISLitBuffer::sort()
{
    if (!m_data || !m_position)
        return;
    qsort(m_data, m_position, sizeof(CISLitNumberEntry), compareLitNumbers);
    int i = 0;
    int amount = 0;
    for (; i < m_position; i++) {
        int isKnown = 0;
        for (int j = amount - 1; j >= 0 && (!isKnown && j >= amount - 3); j--) {
            if (m_data[j].m_type == m_data[i].m_type && m_data[j].m_low <= m_data[i].m_low && m_data[j].m_high >= m_data[i].m_high && m_data[j].m_side == m_data[i].m_side)
                isKnown = 1;
        }
        if (!isKnown) {
            if (amount != i)
                memcpy(&m_data[amount], &m_data[i], sizeof(CISLitNumberEntry));
            amount++;
        }
    }
    m_position = amount;
}

int CISLitBuffer::find(int number, int first) const
{
    if (!m_data || !isGreater(m_position, first))
        return -1;
    int low = first;
    int high = m_position;
    while (high > low + 1) {
        int middle = (low + high) / 2;
        if (m_data[middle].m_low > number)
            high = middle;
        else
            low = middle;
    }
    if (m_data[low].m_low != number)
        return -1;
    while (low > first && m_data[low - 1].m_low == number)
        low--;
    return low;
}

void formatLitNumber(const CISLitNumberEntry *entry, char *text)
{
    if (isMissing(entry) | isMissing(text))
        return;
    const char *side = getLitDirectionName(entry->m_side);
    switch (entry->m_type) {
    case 0:
        sprintf(text, s_number, entry->m_low, side);
        break;
    case 1:
    case 2:
        sprintf(text, s_numberSteps, entry->m_low, entry->m_high, side);
        break;
    case 3:
        sprintf(text, s_numberRange, entry->m_low, entry->m_high, side);
        break;
    default:
        strcpy(text, s_noNumber);
        break;
    }
}

int CISLitBuffer::findSide(const char *text, int previous, int isPrefixAllowed)
{
    if ((isGreater(-1, previous) | isMissing(text)) || !m_data)
        return m_position;
    int first = previous >= 0 ? previous + 1 : 0;
    int number = 0;
    const char *dot = strchr(text + 1, '.');
    if (isDigit(*text)) {
        number = atoi(text);
        int found = find(number, first);
        if (found >= 0) {
            if (dot)
                first = found;
            else
                return found;
        }
    }
    if (dot) {
        int best = m_position;
        int length = 0;
        for (int i = first; i < m_position; i++) {
            char entry[120];
            formatLitNumber(&m_data[i], entry);
            int j = 0;
            while (text[j] == entry[j] && text[j])
                j++;
            if (j > length) {
                best = i;
                length = j;
                if (!entry[j] && !text[j])
                    break;
            } else if (length > 0) {
                int isPassed = length >= dot - text && number > 0;
                if (isPassed && m_data[i].m_low > number)
                    break;
            }
        }
        return best;
    }
    int plainNumber = atoi(text);
    int i;
    for (i = first; i < m_position; i++) {
        switch (m_data[i].m_type) {
        case 0:
            if (plainNumber == m_data[i].m_low)
                return i;
            break;
        case 1:
            if (plainNumber >= m_data[i].m_low && plainNumber <= m_data[i].m_high && !(plainNumber & 1))
                return i;
            break;
        case 2:
            if (plainNumber >= m_data[i].m_low && plainNumber <= m_data[i].m_high && (plainNumber & 1))
                return i;
            break;
        case 3:
            if (plainNumber >= m_data[i].m_low && plainNumber <= m_data[i].m_high)
                return i;
            break;
        }
    }
    if (isPrefixAllowed) {
        if (plainNumber > 0) {
            for (i = first; i < m_position; i++) {
                for (int factor = 10; factor < m_data[i].m_low; factor *= 10) {
                    if (m_data[i].m_low / factor == plainNumber)
                        return i;
                }
            }
            for (i = first; i < m_position; i++) {
                if (isHouseNumberPrefix(plainNumber, m_data[i].m_type, m_data[i].m_low, m_data[i].m_high))
                    return i;
            }
        }
    }
    return m_position;
}
