#ifndef CHBVARIANTCOLUMN_H
#define CHBVARIANTCOLUMN_H

#pragma interface

#include "CHBVariant.h"

struct CHBVariantColumn {
    CHBVariantColumn();
    CHBVariantColumn(const CHBString *name, const CHBVariantValue &value);
    ~CHBVariantColumn() {}
    void assign(const CHBVariantColumn &column) __asm__("FUN_0832b3c4");
    void clear() __asm__("FUN_0832b500");
    const CHBVariantColumn *data() const __asm__("FUN_0832b3b4");
    int read(CHBDmsInputStream &stream) __asm__("FUN_0832b3f8");
    int write(CHBDmsOutputStream &stream) const __asm__("FUN_0832b494");
    void retain() __asm__("FUN_0832b2e4");
    void release() __asm__("FUN_0832b32c");

    const CHBString *m_name;
    CHBVariantValue m_value;
};

#endif
