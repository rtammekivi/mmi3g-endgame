#ifndef CPNAVSTREETICON_H
#define CPNAVSTREETICON_H

#pragma interface
#include "CHBString.h"

class CPNavStreetIcon {
public:
    static int calculateStreetIconId(const CHBString &name, const CHBString &country, CHBString &prefix, int roadType,
                                     int roadNumber, int form) __asm__("FUN_08596470");

private:
    static int frameOf(const CHBString &country, const CHBString &prefix, int roadClass, int roadNumber,
                       const CHBString &name) __asm__("FUN_0859455c");
    static int iconOfFrame(const CHBString &name, unsigned frame, const CHBString &country, int form) __asm__("FUN_08595da8");
};

#endif
