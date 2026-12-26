#ifndef CISLITREADER_H
#define CISLITREADER_H

#pragma interface

#include "CISLitText.h"

struct TLitPoint {
    int m_x;
    int m_y;
};

class CISLitArea {
public:
    CISLitArea();
    void reset() __asm__("FUN_08301d58");
    int hasPosition() const __asm__("FUN_08cc7354");
    int isSet() const __asm__("FUN_08ccb49c");
    int isRectangle() const __asm__("FUN_08cc7368");
    int contains(int x, int y) const __asm__("FUN_08cd1464");

    TLitPoint m_position;
    TLitPoint m_lower;
    TLitPoint m_upper;
};

class CISLitPathEntry {
public:
    CISLitPathEntry();
    void initialise(const char *data) __asm__("FUN_08cd066c");

    const char *m_data;
    int m_offset;
    short m_type;
    short m_length;
    short m_flags;
    short m_count;
    int m_parent;
    const char *m_begin;
    const char *m_end;
    short m_firstChild;
    short m_lastChild;
};

struct CISLitReaderState {
    CISLitReaderState();

    CISLitPathEntry m_entry;
    CISLitLocation m_next;
    const char *m_data;
    short m_index;
};

class CISLitBlockHeader {
public:
    enum { SmallestVersion = 9 };

    CISLitBlockHeader();
    void reset() __asm__("FUN_08ccf670");
    unsigned short getRecordAmount() const { return *(const unsigned short *)(m_data + 10); }
    const unsigned short *getRecord(int index) const { return (const unsigned short *)m_data + index; }
    int isSupported() const { return m_version > SmallestVersion; }

    const char *m_data;
    const char *m_text;
    unsigned short m_size;
    short m_version;
    short m_start;
    int m_block;
};

enum TLitAttribute {
    LitAttributePosition = 34,
    LitAttributeList = 35,
    LitAttributeText = 59,
    LitAttributeTarget = 60,
    LitAttributeIndex = 73,
    LitAttributeRecord = 82,
    LitAttributeRawText = 103,
    LitAttributeTextIndex = 529,
    LitAttributeTextTarget = 530
};

class CISLitReader {
public:
    enum { LevelAmount = 4, RecordMark = 16, ResultInvalid = -5, ResultTruncated = -4, ResultEnd = -3, ResultLast = -2 };

    CISLitReader();
    int open(const char *data, const char *text, const CISLitBlockHeader *header, const CISLitLocation *position, int parent) __asm__("FUN_08cd070c");
    int next() __asm__("FUN_08cd0798");
    void save(CISLitReaderState *state) const __asm__("FUN_08cd13d0");
    void restore(const CISLitReaderState *state) __asm__("FUN_08cd1418");
    void setNext(int block, unsigned short index) __asm__("FUN_08ccf69c");
    int getDepth() const { return m_level; }
    int getCurrentIndex() const { return m_entries[m_level].m_lastChild; }
    const CISLitLocation &getParent() const { return m_parent; }
    int getAttribute() const { return m_value; }
    int getNumber() const { return (int)m_begin; }
    int getSecondNumber() const { return (int)m_end; }
    const char *getString() const { return (const char *)m_parentType; }
    int isRelative() const { return (unsigned short)m_flags >> 12 & 1; }
    static int isText(int result) { return result == 5 || result == 6; }
    static int isData(int result) { return result == 7 || result == 5 || result == 6; }

    const char *m_text;
    const CISLitBlockHeader *m_header;
    int m_isFinished;
    CISLitLocation m_position;
    CISLitLocation m_next;
    CISLitPathEntry m_entries[LevelAmount];
    short m_level;
    short m_flags;
    const char *m_begin;
    const char *m_end;
    CISLitLocation m_parent;
    int m_parentType;
    short m_parentIndex;
    int m_key;
    int m_value;
};

struct CISLitRecordRange {
    short m_type;
    short m_length;
    int m_first;
    short m_last;
};

struct CISLitContinuation {
    unsigned short m_index;
    unsigned short m_offset;
    int m_block;
    unsigned short m_nextIndex;
};

class CISLitCursor {
public:
    CISLitCursor();
    void reset() __asm__("FUN_08cd00fc");
    int isValid() const __asm__("FUN_08cc7380");

    unsigned short m_textOffset;
    unsigned short m_dataOffset;
    int m_block;
    unsigned short m_size;
    short m_length;
    char m_text[256];
    unsigned short m_offsets[256];
    short m_start;
    short m_depth;
    int m_first;
    int m_last;
    char m_kind;
    char m_mode;
    char m_state;
    short m_flags;
    short m_attribute;
    short m_count;
};

class CISLitBlockReader : public CISLitReader {
public:
    CISLitBlockReader();
    void getPoint(int &x, int &y) const
    {
        x = m_point.m_x;
        y = m_point.m_y;
    }
    int getTextOffset() const __asm__("FUN_08cc73d4");
    bool hasMore() const __asm__("FUN_08cc73e4");
    int openBlock(const char *data, const char *text, unsigned short size, int block) __asm__("FUN_08ccf780");
    void saveCursor() __asm__("FUN_08ccfb30");
    void restoreCursor(const CISLitCursor *cursor) __asm__("FUN_08ccfb74");
    int follow(const CISLitContinuation *continuation) __asm__("FUN_08ccfbfc");
    int nextRecord() __asm__("FUN_08ccf84c");
    void getRange(CISLitRecordRange *range) const __asm__("FUN_08ccfdac");

    CISLitLocation m_blockPosition;
    CISLitBlockHeader m_blockHeader;
    CISLitRecordRange m_range;
    const char *m_records;
    int m_isFirst;
    CISLitCursor m_cursor;
    short m_lastIndex;
    TLitPoint m_point;
};

class CISLitRangeReader : public CISLitReader {
public:
    CISLitRangeReader();
    void resetRange() __asm__("FUN_08cceda0");
    int begin(CISLitReader *reader, int isPeek) __asm__("FUN_08ccedbc");
    void skip(CISLitReader *reader) __asm__("FUN_08cceef4");
    int first(unsigned *type, int *low, int *high, const char **side) __asm__("FUN_08ccf1bc");
    int next(unsigned *type, int *low, int *high, const char **side) __asm__("FUN_08ccefac");
    void getLimits(int *lowest, int *highest) __asm__("FUN_08ccf230");
    int isInside(const CISLitReader *reader, int result) const;
    int hasRange() const { return m_isActive != 0; }

    CISLitReaderState m_start;
    short m_isActive;
    short m_index;
    char m_startLevel;
    int m_isComplete;
    unsigned char m_sideBits;
    const char *m_sides;
    int m_lowest;
    int m_highest;
};

#endif
