/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 */
#include "CISLitReader.h"

enum {
    ResultRecord = 1,
    ResultNumber = 2,
    ResultLocation = 3,
    ResultPoint = 4,
    ResultString = 5,
    ResultText = 6,
    ResultBinary = 7,
    RecordEnd = 17,
    GroupEnd = 161
};

#define BYTE(text) ((unsigned char)*(text)++)
#define APPEND(value, text) ((value) << 8 | BYTE(text))

static inline unsigned readByte(const char *&text) { return (unsigned char)*text++; }

static inline unsigned append(unsigned value, const char *&text)
{
    unsigned low = (unsigned char)*text++;
    return low | value << 8;
}

static inline int hasFlag(unsigned flags, int bit) { return flags >> bit & 1; }

static inline int getOpcode(const unsigned short *record) { return *record & 0xff; }

static inline int isOutside(int opcode, int end, int amount) { return opcode != end && amount > 0; }

int CISLitReader::next()
{
    CISLitBlockHeader *header = const_cast<CISLitBlockHeader *>(m_header);
    const char *text = m_text;
    if ((!header || !text) != 0)
        return ResultInvalid;
    CISLitPathEntry *entry = &m_entries[m_level];
    const unsigned short *record = (const unsigned short *)entry->m_data;
    for (;; record += header->m_version) {
        unsigned mask = 0;
        unsigned short flags = record[0];
        short kind = flags;
        if (kind < 0)
            continue;
        unsigned short target = record[1];
        unsigned short attribute = record[2];
        unsigned short key = record[3];
        if (hasFlag(flags, 11)) {
            unsigned value = entry->m_offset;
            int isMatching = 0;
            if ((value >> 16 & record[6]) == record[8] && (value & record[7]) == record[9])
                isMatching = 1;
            if (hasFlag(flags, 10))
                isMatching = !isMatching;
            if (!isMatching)
                continue;
        }
        int result = ResultInvalid;
        switch (kind & 0xff) {
        case 16: {
            unsigned count = record[2];
            if (count) {
                attribute = 82;
                m_begin = (const char *)count;
                result = ResultNumber;
                mask = ~0u;
            } else {
                attribute = 0;
                m_begin = 0;
                result = ResultRecord;
            }
            if (m_isFinished) {
                while (hasFlag(record[header->m_version], 14))
                    record += header->m_version;
                m_isFinished = 0;
            }
            entry->m_firstChild = -1;
            entry->m_lastChild = -1;
            entry->m_flags = 0;
            entry->m_begin = 0;
            entry->m_end = 0;
            break;
        }
        case 17:
            if (entry->m_firstChild >= 0 && entry->m_firstChild + 1 < (unsigned short)entry->m_flags && entry->m_begin) {
                entry->m_firstChild++;
                record = (const unsigned short *)entry->m_begin;
                result = ResultLast;
            } else if (!record[4]) {
                if (m_level > 0) {
                    m_level--;
                    result = 0;
                } else {
                    result = ResultTruncated;
                }
            } else if (record[4] >= header->getRecordAmount()) {
                result = ResultInvalid;
            } else {
                m_isFinished = 0;
                record = header->getRecord(record[4]) - header->m_version;
                result = ResultEnd;
                entry->initialise((const char *)record);
            }
            break;
        case 32: {
            int number = *text++;
            switch (number) {
            case -126:
                number = *text++;
                number = APPEND(number, text);
                number = APPEND(number, text);
                number = APPEND(number, text);
                break;
            case -125:
                number = *text++;
                number = APPEND(number, text);
                number = APPEND(number, text);
                break;
            case -124:
                number = *text++;
                number = APPEND(number, text);
                break;
            }
            m_begin = (const char *)number;
            mask = ~0u;
            result = ResultNumber;
            break;
        }
        case 33: {
            m_begin = (const char *)(int)*text++;
            mask = 0xff;
            result = ResultNumber;
            break;
        }
        case 34: {
            int number = *text++;
            m_begin = (const char *)APPEND(number, text);
            mask = 0xffff;
            result = ResultNumber;
            break;
        }
        case 35: {
            int number = *text++;
            number = APPEND(number, text);
            m_begin = (const char *)APPEND(number, text);
            mask = 0xffffff;
            result = ResultNumber;
            break;
        }
        case 36: {
            int number = *text++;
            number = APPEND(number, text);
            number = APPEND(number, text);
            m_begin = (const char *)APPEND(number, text);
            mask = ~0u;
            result = ResultNumber;
            break;
        }
        case 37: {
            unsigned number = BYTE(text);
            switch (number) {
            case 254:
                number = BYTE(text);
                number = APPEND(number, text);
                number = APPEND(number, text);
                number = APPEND(number, text);
                break;
            case 253:
                number = BYTE(text);
                number = APPEND(number, text);
                number = APPEND(number, text);
                break;
            case 252:
                number = BYTE(text);
                number = APPEND(number, text);
                break;
            }
            m_begin = (const char *)number;
            mask = ~0u;
            result = ResultNumber;
            break;
        }
        case 38: {
            m_begin = (const char *)BYTE(text);
            mask = 0xff;
            result = ResultNumber;
            break;
        }
        case 39: {
            unsigned number = BYTE(text);
            m_begin = (const char *)APPEND(number, text);
            mask = 0xffff;
            result = ResultNumber;
            break;
        }
        case 40: {
            unsigned number = BYTE(text);
            number = APPEND(number, text);
            m_begin = (const char *)APPEND(number, text);
            mask = 0xffffff;
            result = ResultNumber;
            break;
        }
        case 41: {
            unsigned number = BYTE(text);
            number = APPEND(number, text);
            number = APPEND(number, text);
            m_begin = (const char *)APPEND(number, text);
            mask = ~0u;
            result = ResultNumber;
            break;
        }
        case 64: {
            unsigned x;
            unsigned y;
            switch (header->m_start) {
            case 8:
                x = BYTE(text);
                y = BYTE(text);
                break;
            case 12: {
                x = BYTE(text);
                y = BYTE(text);
                unsigned char high = *text++;
                x += (high & 15) << 8;
                y += (high >> 4) << 8;
                break;
            }
            case 16:
                x = BYTE(text);
                x = APPEND(x, text);
                y = BYTE(text);
                y = APPEND(y, text);
                break;
            case 24:
                x = BYTE(text);
                x = append(x, text);
                x = append(x, text);
                y = BYTE(text);
                y = append(y, text);
                y = append(y, text);
                break;
            default:
                x = 0;
                y = 0;
                break;
            }
            m_begin = (const char *)x;
            m_end = (const char *)y;
            result = ResultPoint;
            break;
        }
        case 65: {
            unsigned char code = *text++;
            if (code == 0xff) {
                m_next.m_block = -1;
                m_next.m_index = -1;
            } else if ((signed char)code >= 0) {
                m_next.m_index += code;
            } else {
                switch (code & 0x60) {
                case 0:
                    m_next.m_block += code & 15;
                    break;
                case 32:
                    m_next.m_block -= code & 15;
                    break;
                case 64: {
                    unsigned difference = APPEND(code & 15, text);
                    if (difference >> 11 & 1)
                        difference |= ~0xfff;
                    m_next.m_block += difference;
                    break;
                }
                case 96: {
                    int high = code & 15;
                    switch (high) {
                    case 14:
                        text += 3;
                        break;
                    case 13:
                        m_next.m_block = m_position.m_block + *text++;
                        break;
                    case 12:
                        m_next.m_block = m_position.m_block;
                        break;
                    default: {
                        int low = readByte(text);
                        low = readByte(text) | low << 8;
                        m_next.m_block = high << 16 | low;
                        break;
                    }
                    }
                    break;
                }
                }
                if (!(code >> 4 & 1))
                    m_next.m_index += *text++;
                else
                    m_next.m_index = *text++ << 8 | readByte(text);
            }
            m_parent = m_next;
            result = ResultLocation;
            break;
        }
        case 66:
            m_parentType = (int)text;
            m_parentIndex = entry->m_length;
            text += (unsigned short)entry->m_length;
            result = ResultBinary;
            break;
        case 67:
            m_parentType = (int)text;
            m_parentIndex = entry->m_count;
            text += (unsigned short)entry->m_count;
            if (text <= header->m_text + header->m_size)
                result = ResultString;
            else
                text = m_text;
            break;
        case 68:
            m_parentType = (int)text;
            m_parentIndex = entry->m_count;
            text += (unsigned short)entry->m_count;
            result = ResultText;
            if (text > header->m_text + header->m_size) {
                text = m_text;
                result = ResultInvalid;
            }
            break;
        case 96:
            m_begin = (const char *)(entry->m_parent & 0xff);
            mask = 0xff;
            result = ResultNumber;
            break;
        case 97:
            m_begin = (const char *)(entry->m_parent & 0xffff);
            mask = 0xffff;
            result = ResultNumber;
            break;
        case 98:
            m_begin = (const char *)entry->m_parent;
            mask = ~0u;
            result = ResultNumber;
            break;
        case 99:
            m_begin = (const char *)(int)entry->m_firstChild;
            mask = 0xffff;
            result = ResultNumber;
            break;
        case 100:
            m_begin = (const char *)(int)entry->m_lastChild;
            mask = 0xffff;
            result = ResultNumber;
            break;
        case 101:
            m_parent = m_position;
            m_parent.m_index++;
            if (entry->m_flags)
                m_parent.m_index += entry->m_flags;
            if ((unsigned short)m_parent.m_index >= header->m_block) {
                m_parent.m_block++;
                m_parent.m_index = 0;
            }
            result = ResultLocation;
            break;
        case 128:
            m_begin = (const char *)(record[4] << 16 | record[5]);
            mask = ~0u;
            result = ResultNumber;
            break;
        case 129: {
            unsigned width = record[5];
            int shift = record[4];
            mask = ~0u;
            if (width < 32)
                mask = (1 << width) - 1;
            m_begin = (const char *)((unsigned)entry->m_offset >> shift & mask);
            result = ResultNumber;
            break;
        }
        case 160:
            m_parentType = (int)text;
            m_parentIndex = 0;
            result = ResultRecord;
            if (!entry->m_type) {
                int amount = header->getRecordAmount();
                do {
                    record += header->m_version;
                    amount -= header->m_version;
                } while (isOutside(getOpcode(record), GroupEnd, amount));
                if (amount < 0)
                    result = ResultInvalid;
                attribute = 0;
                key = 0;
            } else if (entry->m_lastChild >= 0) {
                result = ResultInvalid;
            } else {
                entry->m_lastChild = 0;
                entry->m_end = (const char *)record;
            }
            break;
        case 161: {
            int amount = (unsigned short)entry->m_type;
            result = ResultRecord;
            if (!amount || entry->m_lastChild < 0 || !entry->m_end) {
                result = ResultInvalid;
            } else {
                entry->m_lastChild++;
                if (entry->m_lastChild < amount)
                    record = (const unsigned short *)entry->m_end;
                else
                    entry->m_lastChild = -1;
            }
            break;
        }
        case 162:
            m_parentType = (int)text;
            m_parentIndex = 0;
            if (!entry->m_flags) {
                int amount = header->getRecordAmount();
                int version = header->m_version;
                while (isOutside((unsigned char)record[version], RecordEnd, amount)) {
                    record += version;
                    amount -= version;
                }
                attribute = 0;
                key = 0;
                result = ResultRecord;
            } else if (entry->m_firstChild < 0) {
                entry->m_firstChild = 0;
                entry->m_begin = (const char *)record;
                result = ResultLast;
            }
            break;
        case 192: {
            unsigned index = record[4];
            if (!index || index >= header->getRecordAmount()) {
                result = ResultInvalid;
            } else {
                record = header->getRecord(index) - header->m_version;
                m_isFinished = 1;
                result = ResultRecord;
            }
            break;
        }
        case 193:
        case 194: {
            unsigned index = record[4];
            const unsigned short *first;
            if (!index || index >= header->getRecordAmount() || *(first = header->getRecord(index)) != RecordMark) {
                result = ResultInvalid;
            } else if (m_level < LevelAmount - 1) {
                unsigned value = record[5];
                if ((kind & 0xff) == 194)
                    {
                    int shift = value >> 8;
                    int width = value & 0xff;
                    value = entry->m_offset;
                    value >>= shift;
                    value &= (1 << width) - 1;
                }
                m_level++;
                m_entries[m_level].initialise((const char *)first);
                m_entries[m_level].m_parent = value;
                result = -1;
            }
            break;
        }
        case 195:
            break;
        default:
            result = ResultInvalid;
            break;
        }
        switch (target) {
        case 0:
            break;
        case 1:
            if (result == ResultNumber) {
                if (hasFlag(flags, 12))
                    entry->m_type += getNumber();
                else
                    entry->m_type = getNumber();
            }
            break;
        case 2:
            if (result == ResultNumber) {
                if (hasFlag(flags, 12))
                    entry->m_length += getNumber();
                else
                    entry->m_length = getNumber();
            }
            break;
        case 3:
            if (result == ResultNumber) {
                if (hasFlag(flags, 12))
                    header->m_start += getNumber();
                else
                    header->m_start = getNumber();
            }
            break;
        case 4:
            if (result == ResultNumber) {
                if (hasFlag(flags, 12))
                    entry->m_offset = (entry->m_offset & ~mask) | ((entry->m_offset + getNumber()) & mask);
                else
                    entry->m_offset = (entry->m_offset & ~mask) | (getNumber() & mask);
            }
            break;
        case 5:
            if (result == ResultNumber) {
                unsigned wanted = mask << 8;
                if (hasFlag(flags, 12))
                    entry->m_offset = (entry->m_offset & ~wanted) | ((entry->m_offset + (getNumber() << 8)) & wanted);
                else
                    entry->m_offset = (entry->m_offset & ~wanted) | ((getNumber() << 8) & wanted);
            }
            break;
        case 6:
            if (result == ResultNumber) {
                unsigned wanted = mask << 16;
                if (hasFlag(flags, 12))
                    entry->m_offset = (entry->m_offset & ~wanted) | ((entry->m_offset + (getNumber() << 16)) & wanted);
                else
                    entry->m_offset = (entry->m_offset & ~wanted) | ((getNumber() << 16) & wanted);
            }
            break;
        case 7:
            if (result == ResultNumber) {
                unsigned wanted = mask << 24;
                if (hasFlag(flags, 12))
                    entry->m_offset = (entry->m_offset & ~wanted) | ((entry->m_offset + (getNumber() << 24)) & wanted);
                else
                    entry->m_offset = (entry->m_offset & ~wanted) | ((getNumber() << 24) & wanted);
            }
            break;
        case 8:
            if (result == ResultNumber) {
                if (hasFlag(flags, 12))
                    entry->m_flags += getNumber();
                else
                    entry->m_flags = getNumber();
            }
            break;
        case 9:
            if (result == ResultNumber) {
                if (hasFlag(flags, 12))
                    entry->m_count += getNumber();
                else
                    entry->m_count = getNumber();
            }
            break;
        default:
            result = ResultInvalid;
            break;
        }
        if (hasFlag(flags, 13))
            text = m_text;
        if ((attribute || result <= 0) != 0) {
            m_flags = flags;
            m_value = attribute;
            m_key = key;
            entry->m_data = (const char *)(record + header->m_version);
            m_text = text;
            return result;
        }
    }
}
