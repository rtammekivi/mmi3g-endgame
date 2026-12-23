#ifndef TGDBMRDINFORMATION_H
#define TGDBMRDINFORMATION_H

#include "CBlockIterator.h"
#include "CGdbMrdObject.h"
#include "CGdbRawRoute.h"

struct TGdbMrdInformation {
    enum { MaskIdentifier = 1, MaskOffset = 2, MaskIndex = 0x80000000 };

    int hasNoIdentifier() const { return (m_mask ^ MaskIdentifier) & MaskIdentifier; }
    int hasOffset() const { return m_mask >> 1 & 1; }
    int hasState() const { return m_mask >> 3 & 1; }
    int hasField48() const { return m_mask >> 4 & 1; }
    int hasField50() const { return m_mask >> 5 & 1; }
    int hasId() const { return m_mask >> 6 & 1; }
    int hasDestinationIndex() const { return m_mask >> 7 & 1; }
    int hasStartIndex() const { return m_mask >> 8 & 1; }
    int hasDestinationId() const { return m_mask >> 9 & 1; }
    int hasStart() const { return m_mask >> 10 & 1; }
    int hasDestination() const { return m_mask >> 11 & 1; }
    int hasEntry() const { return m_mask >> 12 & 1; }
    int hasExit() const { return m_mask >> 13 & 1; }
    int hasFirstPoint() const { return m_mask >> 14 & 1; }
    int hasNoFirstPoint() const { return (m_mask >> 14 ^ 1) & 1; }
    int hasStartPoint() const { return m_mask >> 15 & 1; }
    int hasFirstTwid() const { return m_mask >> 16 & 1; }
    int hasVectors() const { return m_mask >> 17 & 1; }
    int hasIndex() const { return (m_mask & MaskIndex) != 0; }

    unsigned m_index;
    unsigned m_mask;
    unsigned m_rawVectorAmount;
    CBlockIterator m_data;
    CRouteIdentifier m_identifier;
    int m_40;
    int m_state;
    unsigned short m_48;
    unsigned char m_50;
    int m_id;
    int m_destinationIndex;
    int m_startIndex;
    int m_destinationId;
    TGdbRoutePoint m_start;
    TGdbRoutePoint m_destination;
    TGdbRoutePoint m_entry;
    TGdbRoutePoint m_exit;
    TGdbRoutePoint m_firstPoint;
    TGdbRoutePoint m_startPoint;
    unsigned m_firstTwid;
};

#endif
