/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 strncpy=0x0804b1ac */
#include "CISLitIterator.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" char *strncpy(char *target, const char *source, unsigned size);
int encodeUtf8(int character, char *text) __asm__("FUN_08cd039e");

static inline int isElement(int result, int attribute, int expectedResult, int expectedAttribute)
{
    return (result == expectedResult) & (attribute == expectedAttribute);
}

int CISLitIterator::parseNext(const CISLitLocationList *list, int mode)
{
    if (m_index.m_isFirst)
        return 0;
    if (!hasMore()) {
        m_index.m_isFirst = 1;
        return 0;
    }
    m_index.m_element++;
    m_index.m_part = getTextOffset();
    int index = m_elementIndex;
    int prefix = 0;
    m_elementIndex = 0;
    m_elementStart.reset();
    if (list && m_locationKind)
        resetLitList(const_cast<CISLitLocationList *>(list));
    switch (m_recordType) {
    case 1:
    case 8:
        m_flagsArea = 0;
        m_district.reset();
        m_hasName = 0;
        break;
    case RecordCrossing:
    case RecordCrossingEnd:
        m_text[m_textOffset] = 0;
        m_rawText = 0;
        m_rawTextSize = 0;
        m_rawTextEncoding = 0;
        m_locationType = 0;
        break;
    case RecordCategories:
        m_nameLength = 0;
        m_city.reset();
        m_tileLevel = 0;
        m_tileSize = 0;
        m_tileY = 0;
        m_isHidden = 0;
        m_text[m_textOffset] = 0;
        m_rawText = 0;
        m_categoryTypeAmount = 0;
        m_lastTile = 0;
        m_tileAmount = 0;
        m_rawTextSize = 0;
        m_rawTextEncoding = 0;
        m_tileArea.reset();
        break;
    case RecordLastRange:
        m_poiArea.reset();
        break;
    case RecordTextGroup:
        m_poiAmount = 0;
        m_tileX = 0;
        break;
    }
    int result;
    for (result = nextRecord(); result >= ResultTruncated && (getDepth() > 0 || result > ResultLast); result = nextRecord()) {
        TLitAttribute attribute = static_cast<TLitAttribute>(getAttribute());
        switch (m_recordType) {
        case 1:
        case 2:
        case 3:
        case 8:
            switch (attribute) {
            case LitAttributeIndex:
                if (result == 2) {
                    if (isRelative())
                        index += getNumber();
                    else
                        index = getNumber();
                    m_elementIndex = index;
                }
                break;
            case 517:
                if (result == 2) {
                    if (isRelative())
                        m_flagsArea += getNumber();
                    else
                        m_flagsArea = getNumber();
                }
                break;
            case LitAttributeTarget:
                if (result == 3)
                    m_elementStart = m_parent;
                break;
            case 55:
                if (result == 5 && m_parentIndex == 3) {
                    strncpy(m_name3, getString(), 3);
                    m_name3[3] = 0;
                }
                break;
            case 104:
                if (isElement(m_recordType, result, 1, 3))
                    m_district = m_parent;
                break;
            case 54:
                if (result == 3) {
                    if (m_recordType == 1) {
                        switch (m_key) {
                        case 2:
                            m_elementStart = m_parent;
                            break;
                        case 20:
                            m_district = m_parent;
                            break;
                        }
                    } else if (m_recordType == 2 || m_recordType == 3) {
                        if (m_key == 13)
                            m_elementStart = m_parent;
                    }
                }
                break;
            case 64:
                if (isElement(m_recordType, result, 1, 2))
                    m_nameLength = getNumber();
                break;
            case 84:
                if (isElement(m_recordType, result, 1, 3))
                    m_city = m_parent;
                break;
            }
            break;
        case RecordCategories:
            switch (attribute) {
            case LitAttributeIndex:
                if (result == 2) {
                    if (isRelative())
                        index += getNumber();
                    else
                        index = getNumber();
                    m_elementIndex = index;
                }
                break;
            case LitAttributeTarget:
                if (result == 3)
                    m_elementStart = m_parent;
                break;
            case 64:
                if (result == 2)
                    m_nameLength = getNumber();
                break;
            case 84:
                if (result == 3)
                    m_city = m_parent;
                break;
            case LitAttributePosition:
                if (result == 4)
                    getPoint(m_tileArea.m_position.m_x, m_tileArea.m_position.m_y);

                break;
            case 62:
                if (result == 4)
                    getPoint(m_tileArea.m_lower.m_x, m_tileArea.m_lower.m_y);

                break;
            case 61:
                if (result == 4)
                    getPoint(m_tileArea.m_upper.m_x, m_tileArea.m_upper.m_y);

                break;
            case 117:
                m_isHidden = getNumber();
                break;
            case 116:
                m_tileY = getNumber();
                break;
            case 118:
                if (m_categoryTypeAmount < 4)
                    {
                    m_categoryTypes[m_categoryTypeAmount] = getNumber();
                    m_categoryTypeAmount++;
                }
                break;
            case 78:
                m_lastTile = getNumber();
                break;
            case 119:
                m_tileLevel = getNumber();
                break;
            case 120:
                m_tileSize = getNumber();
                break;
            case 136:
                m_tileAmount = getNumber();
                break;
            case 137:
                if (result == 5 || result == 6) {
                    m_rawText = getString();
                    m_rawTextSize = m_parentIndex;
                    m_rawTextEncoding = result;
                }
                break;
            }
            break;
        case 52:
            switch (attribute) {
            case LitAttributeIndex: {
                int number = getNumber();
                break;
            }
            case 79:
                m_firstTile = getNumber();
                break;
            case LitAttributeTarget:
                if (result == 3)
                    m_elementStart = m_parent;
                break;
            case LitAttributePosition:
                if (result == 4)
                    getPoint(m_tileArea.m_position.m_x, m_tileArea.m_position.m_y);

                break;
            }
            break;
        case RecordCrossing:
            switch (attribute) {
            case 82: {
                int number = getNumber();
                break;
            }
            case 53:
                if (isRelative())
                    prefix += getNumber();
                else
                    prefix = getNumber();
                if (prefix > TextSize - 1 - m_textOffset)
                    prefix = TextSize - 1 - m_textOffset;
                break;
            case LitAttributeText:
                if (result == 5 || result == 6) {
                    int length = m_parentIndex;
                    if (length >= 0) {
                        int maximum = TextSize - 1 - m_textOffset - prefix;
                        if (length > maximum)
                            length = maximum;
                        memcpy(m_text + m_textOffset, m_number, prefix);
                        strncpy(m_text + m_textOffset + prefix, getString(), length);
int end = m_textOffset + prefix + length;
                        m_text[end] = 0;
                        strncpy(m_number, m_text + m_textOffset, end > 14 ? 16 : end);
                        m_isTextCompressed = result == 6;
                    }
                }
                break;
            case 525:
                if (result == -1) {
                    m_area.reset();
                    m_side1 = -1;
                    m_side2 = 0;
                    m_locationType = 1;
                }
                break;
            case LitAttributeList:
                if (result == -1)
                    readList(const_cast<CISLitLocationList *>(list), mode);
                break;
            case LitAttributeTarget:
                if (result == 3)
                    m_elementStart = m_parent;
                break;
            case LitAttributeRawText:
                if (result == 5 || result == 6) {
                    m_rawText = getString();
                    m_rawTextSize = m_parentIndex;
                    m_rawTextEncoding = result;
                }
                break;
            case 523:
                m_side1 = getNumber();
                break;
            case 524:
                m_side2 = getNumber();
                break;
            case LitAttributePosition:
                getPoint(m_area.m_position.m_x, m_area.m_position.m_y);
                break;
            }
            break;
        case RecordNested:
            switch (attribute) {
            case LitAttributeList:
                if (result == -1)
                    readList(const_cast<CISLitLocationList *>(list), mode);
                break;
            case LitAttributeTarget:
                if (result == 3)
                    m_elementStart = m_parent;
                if (mode < 2 && m_nestedIndex > m_index.m_element) {
                    for (int nested = m_nested.next(); nested >= ResultTruncated && (m_nested.getDepth() > 0 || result > ResultLast); nested = m_nested.next()) {
                        if (nested == 3 && m_nested.getAttribute() == 86) {
                            m_nestedStart = m_nested.getParent();
                            break;
                        }
                    }
                }
                break;
            case 86:
                if (result == 3)
                    m_nestedStart = m_parent;
                break;
            }
            break;
        case RecordCrossingEnd:
            switch (attribute) {
            case 83:
                if (result == 2) {
                    unsigned short character = getNumber();
                    if (character <= 255) {
                        m_text[m_textOffset] = character;
                        m_text[m_textOffset + 1] = 0;
                    } else {
                        encodeUtf8(character, m_text + m_textOffset);
                    }
                } else if (result == 5 || result == 6) {
                    int length = m_parentIndex;
                    if (length >= 0) {
                        int maximum = TextSize - 1 - m_textOffset;
                        if (length > maximum)
                            length = maximum;
                        strncpy(m_text + m_textOffset, getString(), length);
                        m_text[m_textOffset + length] = 0;
                        m_isTextCompressed = result == 6;
                    }
                }
                break;
            case LitAttributeList:
                if (result == -1)
                    readList(const_cast<CISLitLocationList *>(list), mode);
                break;
            case LitAttributeTarget:
                if (result == 3)
                    m_elementStart = m_parent;
                break;
            }
            break;
        case RecordLastRange:
            switch (attribute) {
            case 86:
                if (result == 3)
                    m_elementStart = m_parent;
                break;
            case 124:
                if (result == 4)
                    getPoint(m_poiArea.m_position.m_x, m_poiArea.m_position.m_y);

                break;
            case 125:
                if (result == 2) {
                    if (isRelative())
                        index += getNumber();
                    else
                        index = getNumber();
                    m_elementIndex = index;
                }
                break;
            }
            break;
        case RecordFirstRange:
            switch (attribute) {
            case 87:
                if (result == 3)
                m_elementStart = m_parent;
                break;
            }
            break;
        case 51:
            switch (attribute) {
            case LitAttributeIndex:
                if (result == 2) {
                    if (isRelative())
                        index += getNumber();
                    else
                        index = getNumber();
                    m_elementIndex = index;
                }
                break;
            case LitAttributeTarget:
                if (result == 3)
                    m_elementStart = m_parent;
                break;
            }
            break;
        case RecordTextGroup:
            switch (attribute) {
            case LitAttributeTextIndex:
                if (result == 2) {
                    if (isRelative())
                        index += getNumber();
                    else
                        index = getNumber();
                    m_elementIndex = index;
                    if ((m_poiAmount + 1) * sizeof(index) <= sizeof(m_text))
                        memcpy(m_text + m_poiAmount * sizeof(index), &index, sizeof(index));
                    m_poiAmount++;
                }
                break;
            case LitAttributeTextTarget:
                if (result == 3) {
                    m_elementStart = m_parent;
                    if ((m_tileX + 1) * sizeof(m_elementStart) <= sizeof(m_name))
                        memcpy(m_name + m_tileX * sizeof(m_elementStart), &m_elementStart, sizeof(m_elementStart));
                    m_tileX++;
                }
                break;
            }
            break;
        }
    }
    if (result == ResultLast && !m_level)
        m_index.m_isFirst = 0;
    else
        m_index.m_isFirst = 1;
    return 1;
}
