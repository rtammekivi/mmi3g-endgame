#ifndef CMETADATAVALUELIST_H
#define CMETADATAVALUELIST_H

#pragma interface

#include "CHBString.h"

struct SMetadataValue {
    unsigned type;
    int m_4;
    CHBString text;
    unsigned long long number;
};

class CMetadataValueList {
public:
    const SMetadataValue &operator[](int i) const __asm__("FUN_083fea48");
    const SMetadataValue &first() const __asm__("FUN_0878cb3c");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[8];
};

#endif
