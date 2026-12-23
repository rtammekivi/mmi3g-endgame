#ifndef CGXVPPARSER_H
#define CGXVPPARSER_H

#pragma interface

#include "CGXvpPicture.h"

class CGXvpBitReader {
public:
    CGXvpBitReader(const void *data, int size);
    ~CGXvpBitReader();
    unsigned int read(unsigned int count) __asm__("FUN_08d5e2c8");
    int readSigned(int count) __asm__("FUN_08d5e324");
    int readWord() __asm__("FUN_08d5e354");

private:
    const unsigned char *m_cursor;
    const unsigned char *m_end;
    unsigned int m_bit;
};

struct CGXvpBlock {
    unsigned int m_tag;
    unsigned int m_length;
    unsigned int m_count;
    unsigned int m_offsets[1];
};

struct CGXvpGroupEntry {
    const unsigned short &id() const __asm__("FUN_09244a32");

    int m_id;
    int m_firstPath;
    unsigned int m_pathCount;
};

class CGXvpParser {
public:
    CGXvpParser(const unsigned int *data, int version);
    CGXvpPicture *parse() __asm__("FUN_08d5dc0c");

private:
    int findBlocks() __asm__("FUN_08d5d2b8");
    void parseStyles() __asm__("FUN_08d5d5cc");
    void parsePaths() __asm__("FUN_08d5d734");
    void parseGroups() __asm__("FUN_08d5db70");
    void readPaint(CGXvpBitReader &reader, CGXvpPaint &paint) __asm__("FUN_08d5d338");

    const unsigned int *m_data;
    const CGXvpBlock *m_header;
    const CGXvpBlock *m_styles;
    const CGXvpBlock *m_groups;
    const CGXvpBlock *m_paths;
    CGXvpPicture *m_picture;
    int m_version;
};

CGXvpPicture *parseXvpPicture(const unsigned int *data) __asm__("FUN_08d5dc80");

#endif
