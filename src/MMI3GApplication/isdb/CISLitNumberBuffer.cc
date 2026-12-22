/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 qsort=0x08049718 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitDecodeTree.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" int sprintf(char *text, const char *format, ...);
extern "C" char *strcpy(char *target, const char *source);
extern "C" void qsort(void *data, unsigned amount, unsigned size, int (*compare)(const void *, const void *));
extern const char s_number[] __asm__("s_09827b28");
extern const char s_numberSteps[] __asm__("s_09827b30");
extern const char s_numberRange[] __asm__("s_09827b3c");
extern const char s_noNumber[] __asm__("s_09827b48");

static inline int isMissing(const void *data) { return data == 0; }

static inline int isGreater(int first, int second) { return first > second; }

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
