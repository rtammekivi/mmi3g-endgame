/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 strncmp=0x0804b0cc _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitSearch.h"

extern "C" unsigned strlen(const char *text);
extern "C" int strncmp(const char *first, const char *second, unsigned size);

class CISLitPoiHandler {
public:
    enum { Continue = 1 };

    virtual int handlePoi(const CISLitLocation *location, int x, int y, int priority, const char *name, int distance, CISLitDatabaseIterator *iterator) = 0;
};

struct CISLitPosition {
    int isSet() const __asm__("FUN_08cc7354");

    int m_x;
    int m_y;
};

struct CISLitPhone {
    int m_type;
    int m_reserved;
    CISLitPosition m_position;
};

struct CISLitSearchNode {
    CISLitLocation m_start;
    CISLitLocation m_end;
    int m_distance;
};

static inline int isAt(int first, int second) { return first == second; }

static inline int isEnd(int type) { return type == CISLitIterator::RecordCrossingEnd; }

static inline int isTextOpen(const CISLitIterator &iterator) { return iterator.hasIndex() && !isEnd(iterator.m_recordType); }

static inline int isBefore(const CISLitLocation &first, const CISLitLocation &second)
{
    if (first.m_block == second.m_block)
        return (unsigned short)first.m_index < (unsigned short)second.m_index;
    return first.m_block < second.m_block;
}

static inline int isAfter(const CISLitLocation &limit, const CISLitLocation &location)
{
    if (location.m_block == limit.m_block)
        return (unsigned short)location.m_index < (unsigned short)limit.m_index;
    return location.m_block < limit.m_block;
}

static inline short getPriority(const CISLitIterator &iterator) { return iterator.m_firstTile; }

static inline const CISLitArea &getFirstArea(const CISLitIterator &iterator) { return iterator.m_tileArea; }

static inline const CISLitArea &getSecondArea(const CISLitIterator &iterator) { return iterator.m_poiArea; }

static inline int getDistance(const CISLitArea &area, int x, int y)
{
    int distance = 0;
    if (area.m_lower.m_x > x && distance < area.m_lower.m_x - x)
        distance = area.m_lower.m_x - x;
    if (area.m_lower.m_y > y && distance < area.m_lower.m_y - y)
        distance = area.m_lower.m_y - y;
    if (area.m_upper.m_x < x && distance < x - area.m_upper.m_x)
        distance = x - area.m_upper.m_x;
    if (area.m_upper.m_y < y && distance < y - area.m_upper.m_y)
        distance = y - area.m_upper.m_y;
    return distance;
}

static inline const CISLitPhone *getPhone(const CISLitIterator &iterator) { return (const CISLitPhone *)iterator.getPhone(); }

int CISLitSearch::searchName(int x, int y, const char *text, CISLitPoiHandler *handler)
{
    enum { NodeAmount = 400, RecordArea = 52, RecordAreaList = 51 };

    if (!(isAt(m_iterator.m_recordType, RecordArea) || m_iterator.isCrossing()) || !handler)
        return 0;
    CISLitSearchNode nodes[NodeAmount];
    int amount = 1;
    int maximum = 1;
    nodes[0].m_start = m_iterator.getLocation();
    nodes[0].m_end.reset();
    nodes[0].m_distance = 0;
    do {
        int i = 0;
        int nearest = 0;
        int distance = 0;
        for (; i < amount; i++) {
            if (!i || nodes[i].m_distance < distance) {
                distance = nodes[i].m_distance;
                nearest = i;
            }
        }
        CISLitLocation end = nodes[nearest].m_end;
        if (!m_rangeIterator.position(&nodes[nearest].m_start, 0, (int)&m_iterator))
            return 0;
        if (nearest != amount - 1)
            nodes[nearest] = nodes[amount - 1];
        amount--;
        if (m_rangeIterator.m_recordType == RecordArea) {
            CISLitLocation next = end;
            while (m_rangeIterator.m_recordType == RecordArea && (end.m_block < 0 || isAfter(end, m_rangeIterator.getLocation()))) {
                if (x | y) {
                    if (getFirstArea(m_rangeIterator).isSet() && !CISLitSearch::isUnset(m_rangeIterator.getTileStart())) {
                        if (amount < NodeAmount) {
                            CISLitSearchNode &node = nodes[amount];
                            node.m_distance = getDistance(getFirstArea(m_rangeIterator), x, y);
                            node.m_start = m_rangeIterator.getTileStart();
                            node.m_end = next;
                            if (!CISLitSearch::isUnset(m_rangeIterator.getTileEnd())) {
                                if (isAfter(m_rangeIterator.getTileEnd(), m_rangeIterator.getTileStart())) {
                                    if (next.m_block < 0 || isAfter(next, m_rangeIterator.getTileEnd()))
                                        nodes[amount].m_end = m_rangeIterator.getTileEnd();
                                }
                            }
                            if (end.m_block < 0 || isAfter(end, m_rangeIterator.getTileStart()))
                                end = m_rangeIterator.getTileStart();
                            amount++;
                            if (maximum < amount)
                                maximum = amount;
                        }
                    }
                    if (getSecondArea(m_rangeIterator).isSet() && !CISLitSearch::isUnset(m_rangeIterator.getTileEnd())) {
                        if (amount < NodeAmount) {
                            CISLitSearchNode &node = nodes[amount];
                            node.m_distance = getDistance(getSecondArea(m_rangeIterator), x, y);
                            node.m_start = m_rangeIterator.getTileEnd();
                            node.m_end = next;
                            if (!CISLitSearch::isUnset(m_rangeIterator.getTileStart())) {
                                if (isAfter(m_rangeIterator.getTileStart(), m_rangeIterator.getTileEnd())) {
                                    if (next.m_block < 0 || isAfter(next, m_rangeIterator.getTileStart()))
                                        nodes[amount].m_end = m_rangeIterator.getTileStart();
                                }
                            }
                            if (end.m_block < 0 || isAfter(end, m_rangeIterator.getTileEnd()))
                                end = m_rangeIterator.getTileEnd();
                            amount++;
                            if (maximum < amount)
                                maximum = amount;
                        }
                    }
                }
                m_rangeIterator.rewind();
                while (m_rangeIterator.parseNext(0, 0)) {
                    CISLitLocation element = m_rangeIterator.getElementStart();
                    if (handler->handlePoi(&element, m_rangeIterator.getTileArea()->m_position.m_x, m_rangeIterator.getTileArea()->m_position.m_y, getPriority(m_rangeIterator), 0, distance, &m_targetIterator) != CISLitPoiHandler::Continue)
                        return 1;
                }
                if (m_rangeIterator.m_elementAmount)
                    break;
                if (!m_rangeIterator.next())
                    return 0;
            }
        } else if (isTextOpen(m_rangeIterator) && end.m_block < 0) {
            while (m_rangeIterator.parseNext(0, 0)) {
                if (text && strncmp(text, m_rangeIterator.getDisplayText(), strlen(text)))
                    continue;
                if (getPhone(m_rangeIterator)->m_type && getPhone(m_rangeIterator)->m_position.isSet() && isBefore(m_rangeIterator.getElementStart(), m_rangeIterator.getLocation())) {
                    CISLitLocation element = m_rangeIterator.getElementStart();
                    if (handler->handlePoi(&element, ((const CISLitPhone *)m_rangeIterator.getPhone())->m_position.m_x, ((const CISLitPhone *)m_rangeIterator.getPhone())->m_position.m_y, 0, 0, distance, &m_targetIterator) != CISLitPoiHandler::Continue)
                        return 1;
                } else {
                    CISLitLocation element = m_rangeIterator.getElementStart();
                    if (m_targetIterator.position(&element, 0, 0)) {
                        if (m_targetIterator.m_recordType == CISLitIterator::RecordFirstText) {
                            CISLitLocation element = m_rangeIterator.getElementStart();
                            if (handler->handlePoi(&element, m_targetIterator.getTileArea()->m_position.m_x, m_targetIterator.getTileArea()->m_position.m_y, getPriority(m_targetIterator), 0, distance, &m_targetIterator) != CISLitPoiHandler::Continue)
                                return 1;
                        } else if (m_targetIterator.m_recordType == RecordAreaList && amount + 1 < NodeAmount) {
                            while (m_targetIterator.parseNext(0, 0)) {
                                if (m_targetIterator.m_elementIndex == 16) {
                                    nodes[amount].m_distance = 0;
                                    nodes[amount].m_start = m_targetIterator.getElementStart();
                                    nodes[amount].m_end.reset();
                                    amount++;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        } else if (m_rangeIterator.m_recordType == CISLitIterator::RecordCrossingEnd && end.m_block < 0) {
            while (m_rangeIterator.parseNext(0, 0) && amount + 1 < NodeAmount) {
                nodes[amount].m_distance = 0;
                nodes[amount].m_start = m_rangeIterator.getElementStart();
                nodes[amount].m_end.reset();
                amount++;
            }
        }
    } while (amount > 0);
    return 1;
}
