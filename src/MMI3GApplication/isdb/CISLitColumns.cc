/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: atoi=0x0804c9d8 */
#include "CISLitColumns.h"

extern "C" int atoi(const char *text);

static inline int isEven(int number) { return (number & 1) == 0; }

static inline int isOdd(int number) { return number & 1; }

static inline int isMissing(int value) { return value == 0; }

static inline int isTextType(int type) { return (type >= 19 && type <= 20) || type == 22; }

static inline int isNamedType(int type) { return type < 19 || type == 35; }

int CISLitColumns::getNameIndex() const
{
    return isAttribute() && isEven((int)m_type - FirstAttribute) ? ((int)m_type - FirstAttribute) / 2 : -1;
}

void CISLitColumns::reset()
{
    m_type = 1;
    for (int i = 0; i < ColumnAmount; i++)
        m_columns[i].m_text[0] = 0;
    m_text[0] = 0;
    m_lastType = 36;
    m_side = -1;
    m_level = 0;
    m_separator = 0;
    m_mode = 0;
    m_areas[0].reset();
    m_areas[1].reset();
    m_areas[2].reset();
}

int CISLitColumns::isText() const
{
    if (isTextType(m_type) || getNameIndex() >= 0)
        return 1;
    int index = getValueIndex();
    if (index >= 0)
        return isLitTextAttribute(atoi(m_columns[FirstAttribute + index * 2].m_text));
    return 0;
}

int CISLitColumns::getSearchType(unsigned column) const
{
    switch (column) {
    case 0: return 20;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 21;
    case 5: return 5;
    case 6: return 6;
    case 19: return 11;
    case 20: return 12;
    case 21: return 13;
    case 22: return 14;
    case 23: return 15;
    case 24: return 7;
    case 25: return 8;
    case 26: return 9;
    case 27: return 10;
    case 28: return 8;
    case 29: return 3;
    case 30: return 4;
    case 31: return 8;
    case 32: return 9;
    case 33: return 10;
    case 34: return 99;
    case 35: return 19;
    default:
        if (column - FirstAttribute <= 11) {
            if (isEven(column - FirstAttribute))
                return 16;
            return isLitTextAttribute(atoi(m_columns[column - 1].m_text)) ? 18 : 17;
        }
        return 0;
    }
}

const CISLitArea *CISLitColumns::getArea(int column) const
{
    const CISLitArea *area = 0;
    if (column == 34) {
        if (m_areas[2].isSet())
            area = &m_areas[2];
        else if (m_areas[1].isSet())
            area = &m_areas[1];
        else if (m_areas[0].isSet())
            area = &m_areas[0];
    } else {
        switch (column) {
        case 1:
            if (m_areas[0].isSet())
                area = &m_areas[0];
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            area = m_areas[1].isSet() ? &m_areas[1] : 0;
            break;
        case 6:
        case 21:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
            area = m_areas[2].isSet() ? &m_areas[2] : 0;
            break;
        }
    }
    return area;
}

void CISLitColumns::moveSeparator(int column)
{
    if (column >= ColumnAmount)
        return;
    char *text = m_columns[column].m_text;
    bool isFound = false;
    unsigned short index = 0;
    while (index < TextSize && *text && !isFound) {
        if (*text == m_separator)
            isFound = true;
        index++;
        text++;
    }
    if (index == TextSize) {
        m_columns[column].m_text[TextSize - 1] = 0;
        return;
    }
    if (!isFound)
        return;
    char buffer[TextSize];
    text = m_columns[column].m_text;
    copyLitText(buffer, text, TextSize);
    while (index < TextSize && buffer[index]) {
        *text++ = buffer[index];
        index++;
    }
    index = 0;
    while (buffer[index] != m_separator) {
        *text++ = buffer[index];
        index++;
    }
    *text = 0;
}

static inline int isEvenType(int type) { return ~type & 1; }

int CISLitColumns::getValueIndex() const
{
    return isAttribute() && isEvenType(m_type) ? ((int)m_type - FirstAttribute) / 2 : -1;
}

static inline int isNamedColumnType(unsigned type) { return type < 19 || type > 0x7fffffff || type == 35; }

int CISLitColumns::getNextColumn(int column) const
{
    for (;;) {
        column++;
        if ((unsigned)column >= ColumnAmount)
            return -1;
        if (m_columns[column].m_text[0] ||
            (column >= 8 && column <= 16 && isNamedColumnType(m_type) && m_columns[column - 1].m_text[0] &&
             (m_columns[column + 1].m_text[0] || m_type == column || m_type == column + 1)))
            return column;
    }
    return -1;
}
