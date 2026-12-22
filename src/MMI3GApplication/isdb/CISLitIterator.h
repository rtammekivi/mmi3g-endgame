#ifndef CISLITITERATOR_H
#define CISLITITERATOR_H

#pragma interface

class CISLitIterator {
public:
    enum { RecordPoiTile = 35 };

    int getRecordType() const { return m_recordType; }

    char m_state[1068];
    int m_recordType;
    int m_recordNumber;
    char m_1076[948];
    unsigned m_poiAmount;
};

#endif
