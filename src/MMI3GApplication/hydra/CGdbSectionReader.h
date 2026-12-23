#ifndef CGDBSECTIONREADER_H
#define CGDBSECTIONREADER_H

#pragma interface

#include "CBlockIterator.h"
#include "CGnTrace.h"

class CGdbSectionReader : public CBlockIterator {
public:
    CGdbSectionReader();
    void open(const char *data) __asm__("FUN_0924f248");
    int next() __asm__("FUN_0924f284");
    static void readHeader(const char *data, unsigned offset, unsigned short &count, unsigned &size)
        __asm__("FUN_0924f510");

private:
    enum { NoElement = 0xffff };
    enum {
        FieldPriority = 0,
        FieldNameIds = 1,
        FieldKind = 2,
        FieldElement = 3,
        FieldLanguage = 4,
        FieldEnd = 15
    };

    const char *m_start;
    unsigned short m_count;
    unsigned short m_remaining;
    unsigned short m_priority;
    unsigned short m_nameIndex;
    unsigned m_nameKey;
    unsigned short m_nameIdsOffset;
    unsigned char m_language;
    unsigned char m_kind;
    unsigned short m_element;
};

#endif
