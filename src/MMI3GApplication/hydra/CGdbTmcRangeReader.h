#ifndef CGDBTMCRANGEREADER_H
#define CGDBTMCRANGEREADER_H

#pragma interface

#include "CBlockIterator.h"

class CGdbTmcLocation {
public:
    CGdbTmcLocation() {}
    CGdbTmcLocation(unsigned value) { set(value); }
    void set(unsigned value) __asm__("FUN_09250ca0");

    unsigned m_code : 16;
    unsigned m_direction : 3;
    unsigned m_isReverse : 1;
    unsigned m_country : 4;
    unsigned m_table : 6;
    unsigned m_isFirst : 1;
    unsigned m_isLast : 1;
};

class CGdbTmcRangeReader {
public:
    CGdbTmcRangeReader();
    ~CGdbTmcRangeReader();
    void readHeader() __asm__("FUN_09252288");
    void restart() __asm__("FUN_092523dc");
    void open(const char *data) __asm__("FUN_09252434");
    void setData(const char *data) __asm__("FUN_09252440");
    void next() __asm__("FUN_09252490");
    void readNextSegment();
    void readElement();
    void readElements();
    CGdbTmcLocation get(int index) const __asm__("FUN_092526a0");

    enum { MaxElements = 30, ValueMask = 0x3fffffff };

    int m_isOpen;
    int m_isValid;
    int m_hasHeader;
    int m_size;
    int m_numberOfRanges;
    int m_range;
    int m_isShort;
    int m_isList;
    char m_kind;
    int m_hasNextSegment;
    int m_nextSegment;
    const char *m_data;
    CBlockIterator m_reader;
    int m_segment;
    CGdbTmcLocation m_location;
    unsigned m_values[MaxElements];
    int m_count;
};

#endif
