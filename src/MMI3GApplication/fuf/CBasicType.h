#ifndef CBASICTYPE_H
#define CBASICTYPE_H

#pragma interface

#include "CFeatureNode.h"

class CBasicType : public CFeatureNode {
public:
    CBasicType();
    CFeatureRef unifyReversed(const CFeatureRef &other, CConstituentNode *left, CConstituentNode *right) __asm__("FUN_08e73728");
    CFeatureRef unifyTop() __asm__("FUN_08e73890");
    CFeatureRef unifyTopLeft() __asm__("FUN_08e738e0");
    CFeatureRef unifyTopRight() __asm__("FUN_08e73930");
    CFeatureRef combineWith(const CFeatureRef &other) __asm__("FUN_08e73a28");
    CFeatureRef unifyNormal(const CFeatureRef &other) __asm__("FUN_08e7473c");
    CFeatureRef unifySpecial(const CFeatureRef &other) __asm__("FUN_08e75048");
    CFeatureRef unifyQuoted(const CFeatureRef &other) __asm__("FUN_08e757f8");
    CFeatureRef freeze() __asm__("FUN_08e74d3c");
    CFeatureRef intersectNormal(const CFeatureRef &other) __asm__("FUN_08e74e90");
    CHBString describeAny() const __asm__("FUN_08e74e34");
    CHBString describe() const __asm__("FUN_08e75634");
};

#endif
