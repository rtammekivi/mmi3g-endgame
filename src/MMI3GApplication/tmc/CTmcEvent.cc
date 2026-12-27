/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CTmcEventPartListC1Ev=0x080d5ba4 _ZN17CTmcEventPartListC1ERKS_=0x080d69a4 _ZN19CTmcEventPhraseListC1Ev=0x080d47f4 _ZN19CTmcEventPhraseListC1ERKS_=0x080d737c _ZN18CTmcQuantifierListC1Ev=0x080d47b4 _ZN18CTmcQuantifierListC1ERKS_=0x080d64d0 _ZN15CTmcStretchListC1Ev=0x080d47d4 _ZN15CTmcStretchListC1ERKS_=0x080d65cc _ZN17CTmcReceptionInfoC1Ev=0x080f7ec0 memcpy=0x08049910 _ZTV13CTmcEventData=0x093e2cac _ZTV9CTmcEvent=0x093e2c9c _ZN13CTmcEventDataC1Ev=0x080f59ec _ZN13CTmcEventDataC2Ev=0x080f5a6c _ZN13CTmcEventDataC2ERKS_=0x080ec07c _ZN13CTmcEventDataC1ERKS_=0x080e30cc _ZN10CTmcIdListC1Ev=0x08073e7c _ZN9CTmcEventC1ERK13CTmcEventDataP16CTmcSharedMemoryjP17CTmcEventResolveri=0x080f534c _ZN12CTmcPositionC1Ev=0x080d4288 _ZN14CTmcQuantifierC1Ev=0x080f7dac _ZN11CTmcStretchC1Eiii=0x080f7e3a _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CTmcSharedMemory.h"
#include "tmcEvents.h"

void *hbMemset(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");

int convertPosition(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");

CHBString tmcCountryName(const unsigned short &country) __asm__("FUN_080d2ecc");

extern const char s_receptionInfo[] __asm__("s_093e6de0");
extern const char s_listSeparator[] __asm__("s_093e6e28");
extern const char s_number[] __asm__("s_093e6e2c");
extern const char s_unmappedCodes[] __asm__("s_093e6e30");
extern const char s_pair[] __asm__("s_093e6e48");
extern const char s_affectedLocations[] __asm__("s_093e6e50");
extern const char s_wgs84[] __asm__("s_093e6e68");
extern const char s_space[] __asm__("s_093e6e74");
extern const char s_summary[] __asm__("s_093e6e78");
extern const char s_header[] __asm__("s_093e6ee8");
extern const char s_road[] __asm__("s_093e6f30");
extern const char s_generalPart[] __asm__("s_093e6f48");
extern const char s_trafficEvent[] __asm__("s_093e6f64");
extern const char s_route[] __asm__("s_093e6f8c");
extern const char s_area[] __asm__("s_093e6fe4");
extern const char s_text[] __asm__("s_093e702c");

class CTmcEventResolver {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual int resolve(unsigned offset, int context, CTmcEvent *event);
};

CTmcEventData::CTmcEventData()
    : m_id(0), m_routeId(0), m_length(0), m_averageSpeed(0), m_distance(0), m_distanceToEnd(0), m_lastExit(0)
{
}

CTmcEventData::CTmcEventData(const CTmcEventData &other)
    : m_id(other.m_id), m_parts(other.m_parts), m_phrases(other.m_phrases), m_quantifiers(other.m_quantifiers),
      m_stretches(other.m_stretches), m_receptionInfo(other.m_receptionInfo), m_routeId(other.m_routeId),
      m_length(other.m_length), m_averageSpeed(other.m_averageSpeed), m_distance(other.m_distance),
      m_distanceToEnd(other.m_distanceToEnd), m_lastExit(other.m_lastExit), m_providerName(other.m_providerName)
{
}

CTmcEvent::CTmcEvent(const CTmcEventData &data, CTmcSharedMemory *memory, unsigned offset,
                     CTmcEventResolver *resolver, int context)
    : CTmcEventData(data), m_isOnRoute(0), m_isWarning(0), m_hasLocationText(0), m_isUrgent(0),
      m_isExtremelyUrgent(0), m_isOppositeDirection(0), m_isTmcDirection(0), m_countryCode(0), m_areaDistance(0),
      m_areaDirection(0)
{
    if (memory) {
        memory->readOnRoute(offset, m_isOnRoute);
        memory->readCountryCode(offset, m_countryCode);
        memory->readUrgent(offset, m_isUrgent);
        memory->readExtremelyUrgent(offset, m_isExtremelyUrgent);
        memory->readOppositeDirection(offset, m_isOppositeDirection);
        memory->readLocationText(offset, m_hasLocationText);
        memory->readTmcDirection(offset, m_isTmcDirection);
        readStretches(memory, offset);
        readQuantifiers(memory, offset);
        unsigned short *codes = new unsigned short[8];
        memory->readUnmappedCodes(offset, codes, 8);
        const unsigned short *code = codes;
        for (int i = 8; i != 0; i--)
            m_unmappedCodes.append(*code++);
        delete[] codes;
    }
    if (resolver)
        resolver->resolve(offset, context, this);
}

void CTmcEvent::readQuantifiers(CTmcSharedMemory *memory, unsigned offset)
{
    if (memory) {
        unsigned short codes[32];
        unsigned char details[32];
        unsigned char count = memory->readQuantifiers(offset, 32, codes, details);
        CTmcQuantifier quantifier;
        for (int i = 0; i < count; i++) {
            quantifier.m_code = codes[i];
            int value = details[i] >> 1 & 95 | (details[i] & 64) << 1;
            if (details[i] & 1)
                value |= 32;
            quantifier.m_value = value;
            m_quantifiers.append(quantifier);
        }
    }
}

void CTmcEvent::readStretches(CTmcSharedMemory *memory, unsigned offset)
{
    if (memory) {
        CTmcPosition position;
        int longitude;
        int latitude;
        memory->readPosition(offset, 0, position);
        if (position.m_x || position.m_y) {
            convertPosition(3, position.m_x, position.m_y, 5, &longitude, &latitude);
            m_stretches.append(CTmcStretch(longitude, latitude, position.m_code));
        }
        memory->readPosition(offset, 1, position);
        if (position.m_x || position.m_y) {
            convertPosition(3, position.m_x, position.m_y, 5, &longitude, &latitude);
            m_stretches.append(CTmcStretch(longitude, latitude, position.m_code));
        }
    }
}

CHBString CTmcEvent::receptionInfoToString() const
{
    CHBString text;
    const CTmcReceptionInfo &info = receptionInfo();
    text.format(s_receptionInfo, info.m_expires, info.m_firstReceived, info.m_lastReceived, info.m_localTimeOffset);
    return text;
}

CHBString CTmcEvent::unmappedCodesToString() const
{
    CHBString text;
    CHBString codes;
    for (int i = 0; i < m_unmappedCodes.count(); i++) {
        if (!codes.isEmpty())
            codes.append(s_listSeparator);
        CHBString code;
        code.format(s_number, m_unmappedCodes[i]);
        codes.append(code);
    }
    text.format(s_unmappedCodes, codes.c_str());
    return text;
}

CHBString CTmcEvent::phraseCodes() const
{
    CHBString text;
    for (int i = 0; i < m_phrases.count(); i++) {
        if (!text.isEmpty())
            text.append(s_listSeparator);
        CHBString code;
        code.format(s_number, m_phrases[i].m_code);
        text.append(code);
    }
    return text;
}

CHBString CTmcEvent::phraseTexts() const
{
    CHBString text;
    for (int i = 0; i < m_phrases.count(); i++) {
        if (!text.isEmpty())
            text.append(s_listSeparator);
        text.append(m_phrases[i].m_text);
    }
    return text;
}

CHBString CTmcEvent::quantifiersToString() const
{
    CHBString text;
    CHBString pairs;
    for (int i = 0; i < m_quantifiers.count(); i++) {
        const CTmcQuantifier &quantifier = m_quantifiers[i];
        CHBString pair;
        pair.format(s_pair, quantifier.m_code, quantifier.m_value);
        pairs.append(pair);
    }
    text.format(s_affectedLocations, pairs.c_str());
    return text;
}

CHBString CTmcEvent::stretchesToString() const
{
    CHBString text;
    CHBString pairs;
    for (int i = 0; i < m_stretches.count(); i++) {
        const CTmcStretch &stretch = m_stretches[i];
        CHBString pair;
        pair.format(s_pair, stretch.m_begin, stretch.m_end);
        pairs.append(pair);
    }
    text.format(s_wgs84, pairs.c_str());
    return text;
}

CHBString CTmcEvent::roadCode() const
{
    CHBString text;
    for (int i = 0; i < m_parts.count(); i++) {
        const CTmcEventPart &part = m_parts[i];
        if (part.m_group == CTmcEventPart::GENERAL && part.m_kind == 4)
            text = part.m_text;
    }
    return text;
}

unsigned CTmcEvent::roadClass() const
{
    unsigned roadClass = 6;
    for (int i = 0; i < m_parts.count(); i++) {
        const CTmcEventPart &part = m_parts[i];
        if (part.m_group == CTmcEventPart::GENERAL && part.m_kind == 4) {
            const char *code = part.m_text.c_str();
            switch (code[13]) {
            case '1':
                switch (code[15]) {
                case '0':
                    roadClass = 5;
                    break;
                case '1':
                    roadClass = 1;
                    break;
                case '2':
                    roadClass = 2;
                    break;
                case '3':
                    roadClass = 3;
                    break;
                case '4':
                    roadClass = 4;
                    break;
                default:
                    roadClass = 6;
                }
                break;
            case '2':
                switch (code[15]) {
                case '1':
                    roadClass = 1;
                    break;
                default:
                    roadClass = 6;
                }
                break;
            default:
                roadClass = 6;
            }
        }
    }
    return roadClass;
}

CHBString CTmcEvent::otherLocation() const
{
    CHBString text;
    for (int i = 0; i < m_parts.count(); i++) {
        const CTmcEventPart &part = m_parts[i];
        if (part.m_group == CTmcEventPart::OTHER) {
            if (!text.isEmpty())
                text.append(s_listSeparator);
            text.append(part.m_text);
        }
    }
    return text;
}

CHBString CTmcEvent::endLocation() const
{
    CHBString text;
    for (int i = 0; i < m_parts.count(); i++) {
        const CTmcEventPart &part = m_parts[i];
        if (part.m_group == CTmcEventPart::END) {
            if (!text.isEmpty())
                text.append(s_listSeparator);
            text.append(part.m_text);
        }
    }
    return text;
}

CHBString CTmcEvent::beginLocation() const
{
    CHBString text;
    for (int i = 0; i < m_parts.count(); i++) {
        const CTmcEventPart &part = m_parts[i];
        if (part.m_group == CTmcEventPart::BEGIN) {
            if (!text.isEmpty())
                text.append(s_listSeparator);
            text.append(part.m_text);
        }
    }
    return text;
}

CHBString CTmcEvent::furtherDirections() const
{
    CHBString text;
    int separator = 0;
    for (int i = 0; i < m_parts.count(); i++) {
        const CTmcEventPart &part = m_parts[i];
        if (part.m_group == CTmcEventPart::GENERAL) {
            switch (part.m_kind) {
            case 0:
            case 1:
            case 2:
                if (separator == 1)
                    separator = -1;
                break;
            case 3:
                if (separator == 0) {
                    separator = 1;
                } else if (separator == 1) {
                    separator = -1;
                } else {
                    if (!text.isEmpty())
                        text.append(s_space);
                    text.append(part.m_text);
                }
                break;
            }
        }
    }
    return text;
}

CHBString CTmcEvent::secondDirection() const
{
    CHBString text;
    int separator = 0;
    for (int i = 0; i < m_parts.count(); i++) {
        const CTmcEventPart &part = m_parts[i];
        if (part.m_group == CTmcEventPart::GENERAL) {
            switch (part.m_kind) {
            case 0:
            case 1:
            case 2:
                if (separator == 1)
                    separator = -1;
                break;
            case 3:
                if (separator == 0) {
                    separator = 1;
                } else if (separator == 1) {
                    separator = -1;
                    text = part.m_text;
                }
                break;
            }
        }
    }
    return text;
}

CHBString CTmcEvent::firstDirection() const
{
    CHBString text;
    int separator = 0;
    for (int i = 0; i < m_parts.count(); i++) {
        const CTmcEventPart &part = m_parts[i];
        if (part.m_group == CTmcEventPart::GENERAL) {
            switch (part.m_kind) {
            case 0:
            case 1:
            case 2:
                if (separator == 1)
                    separator = -1;
                break;
            case 3:
                if (separator == 0) {
                    separator = 1;
                    text = part.m_text;
                } else if (separator == 1) {
                    separator = -1;
                }
                break;
            }
        }
    }
    return text;
}

CHBString CTmcEvent::roadNumber() const
{
    CHBString text;
    for (int i = 0; i < m_parts.count(); i++) {
        const CTmcEventPart &part = m_parts[i];
        if (part.m_group == CTmcEventPart::GENERAL) {
            switch (part.m_kind) {
            case 1:
                if (!text.isEmpty())
                    text.append(s_listSeparator);
                text.append(part.m_text);
                break;
            }
        }
    }
    return text;
}

CHBString CTmcEvent::roadName() const
{
    unsigned count = 0;
    CHBString number = roadNumber();
    char digits[10];
    hbMemset(digits, 0, sizeof(digits));
    for (unsigned i = 0; i < (unsigned)number.length(); i++) {
        if ((unsigned)number.charAt(i) > '/' && (unsigned)number.charAt(i) <= ':') {
            if (count < sizeof(digits))
                digits[count++] = number.charAt(i);
        } else if (count != 0) {
            break;
        }
    }
    if (count < sizeof(digits))
        digits[count] = 0;
    else
        digits[0] = 0;
    return CHBString(digits);
}

CHBString CTmcEvent::areaName() const
{
    CHBString text;
    for (int i = 0; i < m_parts.count(); i++) {
        const CTmcEventPart &part = m_parts[i];
        if (part.m_group == CTmcEventPart::GENERAL) {
            switch (part.m_kind) {
            case 0:
            case 1:
            case 2:
                if (!text.isEmpty())
                    text.append(s_listSeparator);
                text.append(part.m_text);
                break;
            }
        }
    }
    return text;
}

CHBString CTmcEvent::toString() const
{
    CHBString text;
    text.format(s_summary, id(), isOnRoute() ? 1 : 0, hasLocationText() ? 1 : 0, isWarning() ? 1 : 0, isUrgent() ? 1 : 0,
                isExtremelyUrgent() ? 1 : 0, isTmcDirection() ? 1 : 0, areaName().c_str(), firstDirection().c_str(),
                secondDirection().c_str(), beginLocation().c_str(), endLocation().c_str());
    return text;
}

CHBString CTmcEvent::locationText() const
{
    CHBString none;
    for (int i = 0; i < m_parts.count(); i++) {
        if (m_parts[i].m_group == CTmcEventPart::GENERAL && m_parts[i].m_kind == 0)
            return m_parts[i].m_text;
    }
    return none;
}

void CTmcEvent::dump(CTmcStringList &lines) const
{
    CHBString line;
    line.format(s_header, id(), roadClass(), isWarning() ? 1 : 0, isUrgent() ? 1 : 0, isExtremelyUrgent() ? 1 : 0,
                isTmcDirection() ? 1 : 0);
    lines.append(line);
    line.format(s_road, roadNumber().c_str(), areaName().c_str(), roadName().c_str());
    lines.append(line);
    line.format(s_generalPart, firstDirection().c_str(), secondDirection().c_str(), furtherDirections().c_str());
    lines.append(line);
    line.format(s_trafficEvent, beginLocation().c_str(), endLocation().c_str(), otherLocation().c_str(),
                phraseTexts().c_str(), phraseCodes().c_str());
    lines.append(line);
    line.format(s_route, isOnRoute(), routeId(), length(), averageSpeed(), distance(), distanceToEnd(), lastExit(),
                isOppositeDirection());
    lines.append(line);
    line.format(s_area, hasLocationText(), locationText().c_str(), roadCode().c_str(), tmcCountryName(countryCode()).c_str(),
                providerName().c_str(), areaDistance(), areaDirection());
    lines.append(line);
    line.format(s_text, stretchesToString().c_str());
    lines.append(line);
    line.format(s_text, quantifiersToString().c_str());
    lines.append(line);
    line.format(s_text, receptionInfoToString().c_str());
    lines.append(line);
    line.format(s_text, unmappedCodesToString().c_str());
    lines.append(line);
}
