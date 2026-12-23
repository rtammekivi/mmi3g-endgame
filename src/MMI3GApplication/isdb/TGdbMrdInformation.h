#ifndef TGDBMRDINFORMATION_H
#define TGDBMRDINFORMATION_H

#include "CGdbMrdObject.h"

struct TGdbMrdInformation {
    enum { MaskIdentifier = 1, MaskOffset = 2, MaskIndex = 0x80000000 };

    int hasNoIdentifier() const { return (m_mask ^ MaskIdentifier) & MaskIdentifier; }
    int hasOffset() const { return m_mask >> 1 & 1; }
    int hasIndex() const { return (m_mask & MaskIndex) != 0; }

    unsigned m_index;
    unsigned m_mask;
    unsigned m_rawVectorAmount;
    const unsigned char *m_data;
    int m_dataSize;
    CRouteIdentifier m_identifier;
};

#endif
