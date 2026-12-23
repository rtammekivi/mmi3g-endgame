#ifndef CPATTERNTYPE_H
#define CPATTERNTYPE_H

#pragma interface

#include "CFeatureNode.h"

void *operator new(unsigned size) throw();

class CTypeInfoSet {
public:
    int seek(const CHBString *key) const __asm__("FUN_08c7bd40");
    int first() const __asm__("FUN_08c7bdbc");
    int next(int position) const __asm__("FUN_08c7bd84");
    int contains(const CHBString *key) const { return seek(key) != 0; }

    int m_0;
};

extern const CHBString *patternSetName __asm__("d_09d115a4");
extern const CHBString *pathSetName __asm__("d_09d115a8");
extern const CHBString *constituentSetName __asm__("d_09d115ac");

struct CFeatureValueList {
    CFeatureRef getValue() __asm__("FUN_08e6d474");

    int m_0;
};

struct CFeatureEntry {
    int m_0[27];
    CFeatureValueList m_values;
};

CFeatureEntry *getFeatureEntry(const CConstituentNode *node) __asm__("FUN_08e6dde4");

#endif
