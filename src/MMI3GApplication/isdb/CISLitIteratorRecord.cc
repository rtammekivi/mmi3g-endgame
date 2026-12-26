/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 strncpy=0x0804b1ac */
#include "CISLitIterator.h"

extern "C" char *strncpy(char *target, const char *source, unsigned size);

int CISLitIterator::parse()
{
    while (!m_index.m_isFirst)
        parseNext(0, 2);
    int recordType = 0;
    m_recordAmount = getTextOffset();
    if (hasMore()) {
        m_recordNumber = m_position.getIndex();
        m_isRestored = 1;
        int result;
        for (result = nextRecord(); result >= ResultTruncated && (getDepth() > 0 || result > ResultLast); result = nextRecord()) {
            TLitAttribute attribute = static_cast<TLitAttribute>(getAttribute());
            if ((attribute == LitAttributeRecord) & (result == 2)) {
                if (getDepth() != 0 && recordType != 0)
                    continue;
                recordType = getNumber();
            }
            switch (static_cast<TLitRecordType>(recordType)) {
            case 0: {
                int number = getNumber();
                break;
            }
            case 1:
                switch (attribute) {
                case 39:
                case 40: {
                    int number = getNumber();
                    break;
                }
                case LitAttributeRecord:
                    m_poiKey = 0;
                    m_lowestValue = 0;
                    m_highestValue = 0;
                    m_country.reset();
                    m_state1.reset();
                    m_nameLength = 0;
                    m_city.reset();
                    m_district.reset();
                    m_street.reset();
                    m_crossing.reset();
                    m_tileY = 0;
                    m_separator = '%';
                    m_hasName = 0;
                    m_name[0] = 0;
                    m_isNameCompressed = 0;
                    break;
                case 518:
                    if (result == 2)
                        m_poiKey = getNumber();
                    break;
                case 46:
                    if (result == 2)
                        m_lowestValue = getNumber();
                    break;
                case 133:
                    if (result == 2)
                        m_highestValue = getNumber();
                    break;
                case 74:
                    if (result == 3)
                        m_country = m_parent;
                    break;
                case 54:
                    if (result == 3 && m_key == 16)
                        m_state1 = m_parent;
                    break;
                case 64:
                    if (result == 2)
                        m_nameLength = getNumber();
                    break;
                case 84:
                    if (result == 3)
                        m_city = m_parent;
                    break;
                case 134:
                    if (result == 2)
                        m_separator = getNumber();
                    break;
                case 1077:
                    if (result == 3)
                        m_street = m_parent;
                    break;
                case 526:
                    if (result == 3)
                        m_crossing = m_parent;
                    break;
                case 517: {
                    int number = getNumber();
                    break;
                }
                case 527:
                    m_tileY = getNumber();
                    break;
                case 528:
                    if (result == 5 || result == 6) {
                        int length = m_parentIndex;
                        if (length >= 0) {
                            if (length > NameSize - 1)
                                length = NameSize - 1;
                            strncpy(m_name, getString(), length);
                            m_name[length] = 0;
                            m_isNameCompressed = result == 6;
                        }
                    }
                    break;
                }
                break;
            case RecordTree:
                switch (attribute) {
                case LitAttributeRecord:
                    m_firstTile = 0;
                    m_poiAmount = 0;
                    m_flagsPoi = -1;
                    break;
                case 33:
                    m_firstTile = getNumber();
                    break;
                case 32:
                    if (isData(result)) {
                        m_poiAmount = m_parentIndex;
                        m_flagsPoi = getString() - m_blockHeader.m_text;
                    }
                    break;
                }
                break;
            case 4:
                switch (attribute) {
                case LitAttributeRecord:
                    m_textStart.reset();
                    m_target.reset();
                    m_category.reset();
                    m_state1.reset();
                    m_address.reset();
                    m_tileArea.reset();
                    break;
                case 102:
                    if (result == 3)
                        m_textStart = m_parent;
                    break;
                case 54:
                    if (result == 3) {
                        switch (m_key) {
                        case 4:
                            m_target = m_parent;
                            break;
                        case 7:
                            m_category = m_parent;
                            break;
                        case 6:
                            m_address = m_parent;
                            break;
                        case 16:
                            m_state1 = m_parent;
                            break;
                        }
                    }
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
                }
                break;
            case RecordCategories:
                switch (attribute) {
                case LitAttributeRecord:
                    m_poiAmount = 0;
                    m_priority = 0;
                    m_nameLength = 0;
                    m_city.reset();
                    break;
                case 68:
                    m_poiAmount = getNumber();
                    break;
                case 67:
                    m_priority = getNumber();
                    break;
                case 64:
                    if (result == 2)
                        m_nameLength = getNumber();
                    break;
                case 84:
                    if (result == 3)
                        m_city = m_parent;
                    break;
                }
                break;
            case 33:
                switch (attribute) {
                case LitAttributeRecord:
                    m_poiAmount = 0;
                    m_priority = 0;
                    m_tileStart.reset();
                    m_tileParent.reset();
                    m_tileChild.reset();
                    break;
                case 76:
                    m_priority = getNumber();
                    break;
                case 65:
                    m_poiAmount = getNumber();
                    break;
                case 95:
                    m_tileStart = m_parent;
                    break;
                case 98:
                    m_tileParent = m_parent;
                    break;
                case 43:
                    m_tileChild = m_parent;
                    break;
                }
                break;
            case 34:
                switch (attribute) {
                case LitAttributeRecord:
                    m_tileArea.reset();
                    m_poiArea.reset();
                    m_tileStart.reset();
                    m_tileEnd.reset();
                    m_tileParent.reset();
                    m_tileChild.reset();
                    m_poiAmount = 0;
                    m_tileX = 0;
                    break;
                case 97:
                    if (result == 4)
                        getPoint(m_tileArea.m_lower.m_x, m_tileArea.m_lower.m_y);
                    break;
                case 96:
                    if (result == 4)
                        getPoint(m_tileArea.m_upper.m_x, m_tileArea.m_upper.m_y);
                    break;
                case 95:
                    m_tileStart = m_parent;
                    break;
                case 100:
                    if (result == 4)
                        getPoint(m_poiArea.m_lower.m_x, m_poiArea.m_lower.m_y);
                    break;
                case 99:
                    if (result == 4)
                        getPoint(m_poiArea.m_upper.m_x, m_poiArea.m_upper.m_y);
                    break;
                case 98:
                    m_tileEnd = m_parent;
                    break;
                case 121:
                    m_tileParent = m_parent;
                    break;
                case 122:
                    m_tileChild = m_parent;
                    break;
                case 66:
                    m_poiAmount = getNumber();
                    break;
                case 123:
                    m_tileX = getNumber();
                    break;
                }
                break;
            case RecordPoiTile:
                switch (attribute) {
                case LitAttributeRecord:
                    m_poiAmount = 0;
                    break;
                case 66:
                    m_poiAmount = getNumber();
                    break;
                }
                break;
            case 52:
                switch (attribute) {
                case LitAttributeRecord:
                    m_textAmount = 0;
                    m_elementAmount = 0;
                    m_firstElement = 0;
                    m_firstTile = 0;
                    m_tileArea.reset();
                    m_poiArea.reset();
                    m_tileStart.reset();
                    m_tileEnd.reset();
                    break;
                case 56:
                    m_textAmount = getNumber() != 0;
                    break;
                case 43:
                    m_elementAmount = getNumber() != 0;
                    break;
                case 101:
                    m_firstElement = getNumber();
                    break;
                case 79:
                    m_firstTile = getNumber();
                    break;
                case 97:
                    if (result == 4)
                        getPoint(m_tileArea.m_lower.m_x, m_tileArea.m_lower.m_y);
                    break;
                case 96:
                    if (result == 4)
                        getPoint(m_tileArea.m_upper.m_x, m_tileArea.m_upper.m_y);
                    break;
                case 95:
                    m_tileStart = m_parent;
                    break;
                case 100:
                    if (result == 4)
                        getPoint(m_poiArea.m_lower.m_x, m_poiArea.m_lower.m_y);
                    break;
                case 99:
                    if (result == 4)
                        getPoint(m_poiArea.m_upper.m_x, m_poiArea.m_upper.m_y);
                    break;
                case 98:
                    m_tileEnd = m_parent;
                    break;
                }
                break;
            case 8:
                switch (attribute) {
                case LitAttributeRecord:
                    m_flagsStreet = 0;
                    m_tileArea.reset();
                    m_hasName = 0;
                    m_target.reset();
                    m_targetText.reset();
                    m_firstChild.reset();
                    m_lastChild.reset();
                    m_firstPoi.reset();
                    m_lastPoi.reset();
                    m_firstStreet.reset();
                    m_lastStreet.reset();
                    m_firstCity.reset();
                    m_lastCity.reset();
                    m_state1.reset();
                    break;
                case 513:
                    m_flagsStreet = getNumber();
                    break;
                case 55:
                    if (result == 5 && m_parentIndex == 3) {
                        strncpy(m_name3, getString(), 3);
                        m_name3[3] = 0;
                    }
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
                case 54:
                    if (result == 3) {
                        switch (m_key) {
                        case 4:
                            m_target = m_parent;
                            break;
                        case 3:
                            m_lastChild = m_parent;
                            break;
                        case 7:
                            m_firstPoi = m_parent;
                            break;
                        case 21:
                            m_lastStreet = m_parent;
                            break;
                        case 16:
                            m_state1 = m_parent;
                            break;
                        }
                    }
                    break;
                case 43:
                    if (result == 3) {
                        switch (m_key) {
                        case 4:
                            m_targetText = m_parent;
                            break;
                        case 21:
                            m_firstCity = m_parent;
                            break;
                        }
                    }
                    break;
                case 42:
                    if (result == 3) {
                        switch (m_key) {
                        case 4:
                            m_firstChild = m_parent;
                            break;
                        case 21:
                            m_lastCity = m_parent;
                            break;
                        }
                    }
                    break;
                }
                break;
            case 2:
                switch (attribute) {
                case LitAttributeRecord:
                    m_flagsStreet = 0;
                    m_flagsCity = 0;
                    m_flagsArea = 0;
                    m_district.reset();
                    m_hasName = 0;
                    m_tileArea.reset();
                    m_target.reset();
                    m_targetText.reset();
                    m_firstChild.reset();
                    m_lastChild.reset();
                    m_firstPoi.reset();
                    m_lastPoi.reset();
                    m_firstStreet.reset();
                    m_lastStreet.reset();
                    m_firstCity.reset();
                    m_lastCity.reset();
                    m_state1.reset();
                    break;
                case 513:
                    m_flagsStreet = getNumber();
                    break;
                case 55:
                    if (result == 5 && m_parentIndex == 3) {
                        strncpy(m_name3, getString(), 3);
                        m_name3[3] = 0;
                    }
                    break;
                case 58:
                    m_flagsCity = getNumber();
                    break;
                case 517:
                    m_flagsArea = getNumber();
                    break;
                case 54:
                    if (result == 3) {
                        switch (m_key) {
                        case 4:
                            m_target = m_parent;
                            break;
                        case 3:
                            m_lastChild = m_parent;
                            break;
                        case 21:
                            m_lastStreet = m_parent;
                            break;
                        case 7:
                            m_firstPoi = m_parent;
                            break;
                        case 16:
                            m_state1 = m_parent;
                            break;
                        }
                    }
                    break;
                case 43:
                    if (result == 3) {
                        switch (m_key) {
                        case 4:
                            m_targetText = m_parent;
                            break;
                        case 7:
                            m_lastPoi = m_parent;
                            break;
                        case 21:
                            m_firstCity = m_parent;
                            break;
                        }
                    }
                    break;
                case 42:
                    if (result == 3) {
                        switch (m_key) {
                        case 4:
                            m_firstChild = m_parent;
                            break;
                        case 7:
                            m_firstStreet = m_parent;
                            break;
                        case 21:
                            m_lastCity = m_parent;
                            break;
                        }
                    }
                    break;
                case 104:
                    m_district = m_parent;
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
                }
                break;
            case 3:
                switch (attribute) {
                case LitAttributeRecord:
                    m_categoryAmount = 0;
                    m_textStart.reset();
                    m_category.reset();
                    m_brand.reset();
                    m_phone.reset();
                    m_tileArea.reset();
                    m_address.reset();
                    m_postalCode.reset();
                    m_state1.reset();
                    m_houseNumber.reset();
                    m_nextText.reset();
                    m_previousText.reset();
                    break;
                case 57:
                    m_categoryAmount = getNumber() != 0;
                    break;
                case 102:
                    if (result == 3)
                        m_textStart = m_parent;
                    break;
                case 54:
                    if (result == 3) {
                        switch (m_key) {
                        case 7:
                            m_category = m_parent;
                            break;
                        case 6:
                            m_address = m_parent;
                            break;
                        case 3:
                            m_postalCode = m_parent;
                            break;
                        case 16:
                            m_state1 = m_parent;
                            break;
                        }
                    }
                    break;
                case 43:
                    if (result == 3 && m_key == 7)
                        m_brand = m_parent;
                    break;
                case 42:
                    if (result == 3 && m_key == 7)
                        m_phone = m_parent;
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
                case 520:
                    if (result == 3)
                        m_houseNumber = m_parent;
                    break;
                case 521:
                    if (result == 3)
                        m_nextText = m_parent;
                    break;
                case 522:
                    if (result == 3)
                        m_previousText = m_parent;
                    break;
                }
                break;
            case RecordFirstText:
                switch (attribute) {
                case LitAttributeRecord:
                    m_textStart.reset();
                    m_tileArea.reset();
                    m_firstTile = 0;
                    m_tileAmount = 0;
                    m_tileKind = -1;
                    m_text[0] = 0;
                    m_isTextCompressed = 0;
                    m_textOffset = 0;
                    m_name[0] = 0;
                    m_isNameCompressed = 0;
                    m_lastTile = 0;
                    m_tileStart.reset();
                    m_tileEnd.reset();
                    m_rawText = 0;
                    m_tileWidth = 0;
                    m_featureAmount = 0;
                    m_rawTextSize = 0;
                    m_rawTextEncoding = 0;
                    m_locationType = 0;
                    break;
                case 102:
                    if (result == 3)
                        m_textStart = m_parent;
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
                case 79:
                    m_firstTile = getNumber();
                    break;
                case 78:
                    m_lastTile = getNumber();
                    break;
                case 115:
                    m_tileAmount = getNumber();
                    break;
                case 113:
                    m_tileKind = getNumber() * 2;
                    break;
                case 114:
                    m_tileKind = getNumber();
                    break;
                case 77:
                    if (result == 5 || result == 6) {
                        int length = m_parentIndex;
                        if (length >= 0) {
                            if (length > TextSize - 1)
                                length = TextSize - 1;
                            strncpy(m_text, getString(), length);
                            m_text[length] = 0;
                            m_isTextCompressed = result == 6;
                            m_textOffset = 0;
                        }
                    }
                    break;
                case 75:
                    if (result == 5 || result == 6) {
                        int length = m_parentIndex;
                        if (length >= 0) {
                            if (length > NameSize - 1)
                                length = NameSize - 1;
                            strncpy(m_name, getString(), length);
                            m_name[length] = 0;
                            m_isNameCompressed = result == 6;
                        }
                    }
                    break;
                case 54:
                    if (result == 3 && m_key == 15)
                        m_tileStart = m_parent;
                    break;
                case 44:
                    if (result == 1) {
                        if ((m_flags & 0xff) == 0xa0) {
                            m_nested = *this;
                            m_nested.save(&m_nestedState);
                        }
                    } else if (result == 4) {
                        m_tileWidth++;
                    }
                    break;
                case LitAttributeRawText:
                    if (result == 5 || result == 6) {
                        m_rawText = getString();
                        m_rawTextSize = m_parentIndex;
                        m_rawTextEncoding = result;
                    }
                    break;
                case 129:
                    m_featureAmount++;
                    if (m_featureAmount > 0 && m_featureAmount <= (unsigned short)m_featureMaximum && m_features) {
                        m_features[m_featureAmount - 1].m_type = getNumber();
                        m_features[m_featureAmount - 1].m_value = 0;
                    }
                    break;
                case 130:
                    if (m_featureAmount > 0 && m_featureAmount <= (unsigned short)m_featureMaximum && m_features)
                        m_features[m_featureAmount - 1].m_value = getNumber();
                    break;
                case 121: {
                    int number = getNumber();
                    break;
                }
                case 131:
                    if (result == 3)
                        m_tileEnd = m_parent;
                    break;
                }
                break;
            case RecordLastText:
                switch (attribute) {
                case LitAttributeRecord:
                    m_name[0] = 0;
                    m_isNameCompressed = 0;
                    break;
                case 132:
                    if (result == 5 || result == 6) {
                        int length = m_parentIndex;
                        if (length >= 0) {
                            if (length > NameSize - 1)
                                length = NameSize - 1;
                            strncpy(m_name, getString(), length);
                            m_name[length] = 0;
                            m_isNameCompressed = result == 6;
                        }
                    }
                    break;
                }
                break;
            case RecordFirstRange:
                switch (attribute) {
                case LitAttributeRecord:
                    m_side = 0;
                    m_elementStart.reset();
                    break;
                case 69:
                    m_side = getNumber();
                    break;
                case 87:
                    m_elementStart = m_parent;
                    break;
                }
                break;
            case RecordLastRange:
                switch (attribute) {
                case LitAttributeRecord:
                    m_sideText = -1;
                    m_lastTile = -1;
                    m_tileArea.reset();
                    m_textAmount = 1;
                    m_ranges.resetRange();
                    m_textStart.reset();
                    break;
                case 85:
                    m_sideText = getNumber();
                    break;
                case LitAttributePosition:
                    if (result == 4)
                        getPoint(m_tileArea.m_position.m_x, m_tileArea.m_position.m_y);
                    break;
                case 102:
                    if (result == 3)
                        m_textStart = m_parent;
                    break;
                case 521:
                    m_lastTile = getNumber();
                    break;
                case 62:
                    if (result == 4)
                        getPoint(m_tileArea.m_lower.m_x, m_tileArea.m_lower.m_y);
                    break;
                case 61:
                    if (result == 4)
                        getPoint(m_tileArea.m_upper.m_x, m_tileArea.m_upper.m_y);
                    break;
                case 52:
                    if (result == -1) {
                        int hasRange = m_ranges.begin(this, 0);
                        m_ranges.skip(this);
                        if (!hasRange)
                            m_ranges.resetRange();
                    }
                    break;
                }
                break;
            case RecordCrossing:
                switch (attribute) {
                case LitAttributeRecord:
                    m_textStart.reset();
                    m_textAmount = 0;
                    m_locationKind = 0;
                    m_textOffset = 0;
                    m_text[0] = 0;
                    m_isTextCompressed = 1;
                    break;
                case 56:
                    m_textAmount = getNumber() != 0;
                    break;
                case 102:
                    m_textStart = m_parent;
                    break;
                case 36:
                    m_locationKind = getNumber();
                    break;
                case 81:
                    if (result == 2) {
                        m_textOffset = 1;
                        m_text[0] = getNumber();
                        m_text[1] = 0;
                    } else if (result == 5 || result == 6) {
                        m_textOffset = m_parentIndex;
                        if (m_textOffset > TextSize - 2)
                            m_textOffset = TextSize - 2;
                        strncpy(m_text, getString(), m_textOffset);
                        m_text[m_textOffset] = 0;
                        m_isTextCompressed = result == 6;
                    }
                    break;
                }
                break;
            case RecordNested:
                switch (attribute) {
                case LitAttributeRecord:
                    m_textStart.reset();
                    m_locationKind = 0;
                    m_textOffset = 0;
                    m_text[0] = 0;
                    m_isTextCompressed = 0;
                    m_nestedIndex = 0;
                    break;
                case 56:
                    m_textAmount = getNumber() != 0;
                    break;
                case 102:
                    m_textStart = m_parent;
                    break;
                case 36:
                    m_locationKind = getNumber();
                    break;
                case 86:
                    if (result == 1) {
                        if ((m_flags & 0xff) == 0xa0) {
                            m_nested = *this;
                            m_nested.save(&m_nestedState);
                        }
                    } else if (result == 3) {
                        m_nestedIndex++;
                    }
                    break;
                }
                break;
            case RecordCrossingEnd:
                switch (attribute) {
                case LitAttributeRecord:
                    m_textStart.reset();
                    m_parentLocation.reset();
                    m_groupLocation.reset();
                    m_textAmount = 0;
                    m_firstElement = 0;
                    m_textOffset = 0;
                    m_locationKind = 0;
                    m_text[0] = 0;
                    m_isTextCompressed = 0;
                    break;
                case 56:
                    m_textAmount = getNumber() != 0;
                    break;
                case 102:
                    m_textStart = m_parent;
                    break;
                case 101:
                    m_firstElement = getNumber();
                    break;
                case 36:
                    m_locationKind = getNumber();
                    break;
                case 81:
                    if (result == 2) {
                        m_textOffset = 1;
                        m_text[0] = getNumber();
                        m_text[1] = 0;
                    } else if (result == 5 || result == 6) {
                        m_textOffset = m_parentIndex;
                        if (m_textOffset > TextSize - 2)
                            m_textOffset = TextSize - 2;
                        strncpy(m_text, getString(), m_textOffset);
                        m_text[m_textOffset] = 0;
                        m_isTextCompressed = result == 6;
                    }
                    break;
                case 45:
                    m_parentLocation = m_parent;
                    break;
                case 54:
                    if (result == 3 && m_key == 19)
                        m_groupLocation = m_parent;
                    break;
                }
                break;
            case RecordRangeList:
                switch (attribute) {
                case LitAttributeRecord:
                    m_target.reset();
                    m_previousGroup.reset();
                    m_nextGroup.reset();
                    m_nextName.reset();
                    m_ranges.resetRange();
                    break;
                case 54:
                    if (result == 3) {
                        switch (m_key) {
                        case 4:
                            m_target = m_parent;
                            break;
                        case 3:
                            m_previousGroup = m_parent;
                            break;
                        case 9:
                            m_nextGroup = m_parent;
                            break;
                        case 19:
                            m_nextName = m_parent;
                            break;
                        }
                    }
                    break;
                case 52:
                    if (result == -1) {
                        m_ranges.begin(this, 0);
                        m_ranges.skip(this);
                    }
                    break;
                }
                break;
            case 17:
                switch (attribute) {
                case LitAttributeRecord:
                    m_targetText.reset();
                    m_brand.reset();
                    break;
                case 514:
                    m_targetText = m_parent;
                    break;
                case 516:
                    m_brand = m_parent;
                    break;
                }
                break;
            case 18:
                switch (attribute) {
                case LitAttributeRecord:
                    m_previousName.reset();
                    m_nameText.reset();
                    break;
                case 54:
                    if (result == 3) {
                        switch (m_key) {
                        case 4:
                            m_previousName = m_parent;
                            break;
                        case 3:
                            m_nameText = m_parent;
                            break;
                        }
                    }
                    break;
                }
                break;
            case RecordRange:
                switch (attribute) {
                case LitAttributeRecord:
                    m_nextGroup.reset();
                    m_target.reset();
                    m_ranges.resetRange();
                    break;
                case 54:
                    if (m_key == 9)
                        m_nextGroup = m_parent;
                    else if (m_key == 8)
                        m_target = m_parent;
                    break;
                case 52:
                    if (result == -1) {
                        m_ranges.begin(this, 0);
                        m_ranges.skip(this);
                    }
                    break;
                }
                break;
            case 51:
                switch (attribute) {
                case LitAttributeRecord:
                    m_elementIndex = 0;
                    break;
                case LitAttributeIndex:
                    m_elementIndex = getNumber();
                    break;
                }
                break;
            case RecordTextGroup:
                switch (attribute) {
                case LitAttributeRecord:
                    m_firstElement = 0;
                    m_elementIndex = 0;
                    break;
                case LitAttributeTextIndex:
                    m_elementIndex = m_firstElement = getNumber();
                    break;
                }
                break;
            case RecordEmpty:
                m_isRestored = 0;
                break;
            }
        }
        if (result == ResultLast && getDepth() == 0) {
            m_index.m_text = m_entries[0].m_flags;
            m_index.m_element = -1;
            m_index.m_isFirst = 0;
            save(&m_state);
        } else {
            m_index.m_text = -1;
            m_index.m_element = -1;
            m_index.m_isFirst = 1;
        }
        switch (recordType) {
        case RecordLastRange:
            if (m_tileArea.hasPosition() && !m_tileArea.isRectangle()) {
                switch (m_sideText) {
                case 0:
                    m_tileArea.m_lower.m_x = m_tileArea.m_position.m_x - 200;
                    m_tileArea.m_lower.m_y = m_tileArea.m_position.m_y - 200;
                    m_tileArea.m_upper.m_x = m_tileArea.m_position.m_x + 200;
                    m_tileArea.m_upper.m_y = m_tileArea.m_position.m_y + 200;
                    break;
                case 1:
                    m_tileArea.m_lower.m_x = m_tileArea.m_position.m_x - 400;
                    m_tileArea.m_lower.m_y = m_tileArea.m_position.m_y - 400;
                    m_tileArea.m_upper.m_x = m_tileArea.m_position.m_x + 400;
                    m_tileArea.m_upper.m_y = m_tileArea.m_position.m_y + 400;
                    break;
                case 2:
                    m_tileArea.m_lower.m_x = m_tileArea.m_position.m_x - 800;
                    m_tileArea.m_lower.m_y = m_tileArea.m_position.m_y - 800;
                    m_tileArea.m_upper.m_x = m_tileArea.m_position.m_x + 800;
                    m_tileArea.m_upper.m_y = m_tileArea.m_position.m_y + 800;
                    break;
                }
            }
            break;
        case RecordFirstRange:
            if (hasIndex())
                m_side = m_index.m_text;
            break;
        }
    } else {
        m_index.m_text = -1;
        m_index.m_element = -1;
        m_isRestored = 0;
        recordType = RecordEmpty;
    }
    m_recordType = recordType;
    return m_isRestored;
}
