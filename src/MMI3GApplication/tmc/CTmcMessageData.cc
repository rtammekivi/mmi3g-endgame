/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CTmcEventPartListC1Ev=0x080d5ba4 _ZN17CTmcEventPartListC1ERKS_=0x080d69a4 _ZN19CTmcEventPhraseListC1Ev=0x080d47f4 _ZN19CTmcEventPhraseListC1ERKS_=0x080d737c _ZN18CTmcQuantifierListC1Ev=0x080d47b4 _ZN18CTmcQuantifierListC1ERKS_=0x080d64d0 _ZN15CTmcStretchListC1Ev=0x080d47d4 _ZN15CTmcStretchListC1ERKS_=0x080d65cc _ZN17CTmcReceptionInfoC1Ev=0x080f7ec0 memcpy=0x08049910 _ZN15CTmcMessageDataC1ERKS_=0x0810df24 _ZN15CTmcMessageDataC1Ev=0x080f6bd0 _ZN15CTmcMessageDataC1EiiiitRK9CHBStringS2_S2_RK17CTmcEventPartListRK19CTmcEventPhraseListRK18CTmcQuantifierListRK15CTmcStretchListRK17CTmcReceptionInfoS2_ittiii=0x080f6c5c */
#include "CTmcMessageData.h"

extern const char s_receptionInfo[] __asm__("s_093e7120");
extern const char s_listSeparator[] __asm__("s_093e717c");
extern const char s_space[] __asm__("s_093e7180");
extern const char s_message[] __asm__("s_093e7184");
extern const char s_pair[] __asm__("s_093e71d8");
extern const char s_affectedLocations[] __asm__("s_093e71e0");
extern const char s_wgs84[] __asm__("s_093e71f8");
extern const char s_header[] __asm__("s_093e7204");
extern const char s_road[] __asm__("s_093e725c");
extern const char s_generalPart[] __asm__("s_093e7274");
extern const char s_trafficEvent[] __asm__("s_093e7290");
extern const char s_route[] __asm__("s_093e72b4");
extern const char s_text[] __asm__("s_093e730c");
extern const char s_area[] __asm__("s_093e7314");

int CTmcMessageData::id() const
{
    return m_id;
}

int CTmcMessageData::changeCount() const
{
    return m_changeCount;
}

bool CTmcMessageData::isOnRoute() const
{
    return (m_flags & 128) > 0;
}

bool CTmcMessageData::isExtremelyUrgent() const
{
    return (m_flags & 64) > 0;
}

bool CTmcMessageData::isUrgent() const
{
    return (m_flags & 32) > 0;
}

bool CTmcMessageData::isRouteCalculationAffected() const
{
    return (m_flags & 16) > 0;
}

bool CTmcMessageData::isBothDirections() const
{
    return (m_flags & 8) > 0;
}

int CTmcMessageData::priority() const
{
    return m_flags & 7;
}

int CTmcMessageData::locationTableNumber() const
{
    return m_code & 63;
}

int CTmcMessageData::routeId() const
{
    return m_routeId;
}

unsigned short CTmcMessageData::length() const
{
    return m_length;
}

unsigned short CTmcMessageData::averageSpeed() const
{
    return m_averageSpeed;
}

int CTmcMessageData::distance() const
{
    return m_distance;
}

int CTmcMessageData::distanceToEnd() const
{
    return m_distanceToEnd;
}

int CTmcMessageData::lastExit() const
{
    return m_lastExit;
}

const CTmcReceptionInfo &CTmcMessageData::receptionInfo() const
{
    return m_receptionInfo;
}

int CTmcMessageData::countryCode() const
{
    return (unsigned)m_code >> 8 & 15;
}

unsigned short CTmcMessageData::country() const
{
    return m_country;
}

const CHBString &CTmcMessageData::countryName() const
{
    return m_countryName;
}

CTmcMessageData::CTmcMessageData()
    : m_id(0), m_code(0), m_changeCount(0), m_flags(0), m_country(0), m_routeId(0), m_length(0), m_averageSpeed(0),
      m_distance(0), m_distanceToEnd(0), m_lastExit(0)
{
}

CTmcMessageData::CTmcMessageData(int id, int code, int changeCount, int flags, unsigned short country,
                                 const CHBString &countryName, const CHBString &roadLetter,
                                 const CHBString &roadNumber, const CTmcEventPartList &parts,
                                 const CTmcEventPhraseList &phrases, const CTmcQuantifierList &quantifiers,
                                 const CTmcStretchList &stretches, const CTmcReceptionInfo &receptionInfo,
                                 const CHBString &providerName, int routeId, unsigned short length,
                                 unsigned short averageSpeed, int distance, int distanceToEnd, int lastExit)
    : m_id(id), m_code(code), m_changeCount(changeCount), m_flags(flags), m_country(country),
      m_countryName(countryName), m_roadLetter(roadLetter), m_roadNumber(roadNumber), m_parts(parts),
      m_phrases(phrases), m_quantifiers(quantifiers), m_stretches(stretches), m_receptionInfo(receptionInfo),
      m_routeId(routeId), m_length(length), m_averageSpeed(averageSpeed), m_distance(distance),
      m_distanceToEnd(distanceToEnd), m_lastExit(lastExit), m_providerName(providerName)
{
}

CTmcMessageData::CTmcMessageData(const CTmcMessageData &other)
    : m_id(other.m_id),
      m_code(other.m_code),
      m_changeCount(other.m_changeCount),
      m_flags(other.m_flags),
      m_country(other.m_country),
      m_countryName(other.m_countryName),
      m_roadLetter(other.m_roadLetter),
      m_roadNumber(other.m_roadNumber),
      m_parts(other.m_parts),
      m_phrases(other.m_phrases),
      m_quantifiers(other.m_quantifiers),
      m_stretches(other.m_stretches),
      m_receptionInfo(other.m_receptionInfo),
      m_routeId(other.m_routeId),
      m_length(other.m_length),
      m_averageSpeed(other.m_averageSpeed),
      m_distance(other.m_distance),
      m_distanceToEnd(other.m_distanceToEnd),
      m_lastExit(other.m_lastExit),
      m_providerName(other.m_providerName)
{
}

CTmcMessageData &CTmcMessageData::operator=(const CTmcMessageData &other)
{
    m_id = other.m_id;
    m_code = other.m_code;
    m_changeCount = other.m_changeCount;
    m_flags = other.m_flags;
    m_country = other.m_country;
    m_countryName = other.m_countryName;
    m_roadLetter = other.m_roadLetter;
    m_roadNumber = other.m_roadNumber;
    m_parts = other.m_parts;
    m_phrases = other.m_phrases;
    m_quantifiers = other.m_quantifiers;
    m_stretches = other.m_stretches;
    m_receptionInfo = other.m_receptionInfo;
    m_routeId = other.m_routeId;
    m_length = other.m_length;
    m_averageSpeed = other.m_averageSpeed;
    m_distance = other.m_distance;
    m_distanceToEnd = other.m_distanceToEnd;
    m_lastExit = other.m_lastExit;
    m_providerName = other.m_providerName;
    return *this;
}

CTmcEventData &CTmcEventData::operator=(const CTmcEventData &other)
{
    m_id = other.m_id;
    m_parts = other.m_parts;
    m_phrases = other.m_phrases;
    m_quantifiers = other.m_quantifiers;
    m_stretches = other.m_stretches;
    m_receptionInfo = other.m_receptionInfo;
    m_routeId = other.m_routeId;
    m_length = other.m_length;
    m_averageSpeed = other.m_averageSpeed;
    m_distance = other.m_distance;
    m_distanceToEnd = other.m_distanceToEnd;
    m_lastExit = other.m_lastExit;
    m_providerName = other.m_providerName;
    return *this;
}

bool CTmcMessageData::isArea() const
{
    return !m_quantifiers.count();
}

CHBString CTmcMessageData::receptionInfoToString() const
{
    CHBString text;
    const CTmcReceptionInfo &info = receptionInfo();
    text.format(s_receptionInfo, info.m_expires, info.m_firstReceived, info.m_lastReceived, info.m_localTimeOffset);
    return text;
}

CHBString CTmcMessageData::roadCode() const
{
    CHBString text;
    for (int i = 0; i < m_parts.count(); i++) {
        const CTmcEventPart &part = m_parts[i];
        if (part.m_group == CTmcEventPart::GENERAL && part.m_kind == 4)
            text = part.m_text;
    }
    return text;
}

CHBString CTmcMessageData::otherLocation() const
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

CHBString CTmcMessageData::furtherDirections() const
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

CHBString CTmcMessageData::secondDirection() const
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

CHBString CTmcMessageData::endLocation() const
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
    if (text.isEmpty())
        text = secondDirection();
    return text;
}

CHBString CTmcMessageData::firstDirection() const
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

CHBString CTmcMessageData::beginLocation() const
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
    if (text.isEmpty())
        text = firstDirection();
    return text;
}

CHBString CTmcMessageData::roadName() const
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

unsigned CTmcMessageData::roadClass() const
{
    unsigned roadClass = 6;
    CHBString name = roadName();
    if (!name.isEmpty()) {
        const char *text = roadName().c_str();
        if (text[0] == 'E') {
            roadClass = 0;
        } else {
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
                case '2':
                    if (text[0] == 'B' && m_country == ('D' << 8 | 'E'))
                        roadClass = 2;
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
    }
    }
    return roadClass;
}

CHBString CTmcMessageData::toString() const
{
    CHBString text;
    text.format(s_message, id(), changeCount(), isOnRoute(), isArea(), isUrgent(), isExtremelyUrgent(),
                roadName().c_str(), firstDirection().c_str(), secondDirection().c_str(), beginLocation().c_str(),
                endLocation().c_str());
    return text;
}

CHBString CTmcMessageData::locationText() const
{
    CHBString none;
    for (int i = 0; i < m_parts.count(); i++) {
        if (m_parts[i].m_group == CTmcEventPart::GENERAL && m_parts[i].m_kind == 0)
            return m_parts[i].m_text;
    }
    return none;
}

CHBString CTmcMessageData::quantifiersToString() const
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

CHBString CTmcMessageData::stretchesToString() const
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

CHBString CTmcMessageData::phraseTexts() const
{
    CHBString text;
    for (int i = 0; i < m_phrases.count(); i++) {
        if (!text.isEmpty())
            text.append(s_listSeparator);
        text.append(m_phrases[i].m_text);
    }
    return text;
}

void CTmcMessageData::dump(CTmcStringList &lines) const
{
    CHBString line;
    line.format(s_header, id(), changeCount(), roadClass(), isUrgent(), isExtremelyUrgent(), isRouteCalculationAffected(),
                priority());
    lines.append(line);
    line.format(s_road, roadName().c_str(), roadNumber().c_str(), roadLetter().c_str());
    lines.append(line);
    line.format(s_generalPart, firstDirection().c_str(), secondDirection().c_str(), furtherDirections().c_str());
    lines.append(line);
    line.format(s_trafficEvent, beginLocation().c_str(), endLocation().c_str(), otherLocation().c_str(),
                phraseTexts().c_str());
    lines.append(line);
    line.format(s_route, isOnRoute(), routeId(), length(), averageSpeed(), distance(), distanceToEnd(), lastExit(),
                isBothDirections());
    lines.append(line);
    line.format(s_area, isArea(), locationText().c_str(), locationTableNumber(), roadCode().c_str(), countryCode(), country(),
                countryName().c_str(), providerName().c_str());
    lines.append(line);
    line.format(s_text, stretchesToString().c_str());
    lines.append(line);
    line.format(s_text, quantifiersToString().c_str());
    lines.append(line);
    line.format(s_text, receptionInfoToString().c_str());
    lines.append(line);
}
