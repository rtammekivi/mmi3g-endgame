#ifndef CGSIGNPOSTTEXT_H
#define CGSIGNPOSTTEXT_H

#pragma interface

#include "CGSignPostParser.h"

struct CGSignPostRoadInfo {
    CGSignPostRoadInfo();
    ~CGSignPostRoadInfo();
    CGSignPostRoadInfo &operator=(const CGSignPostRoadInfo &info) __asm__("FUN_08336c4c");

    CHBString m_country;
    ESignPostRoadType m_roadType;
    CHBString m_state;
    CHBString m_streetNumber;
    CHBString m_suffix;
    CHBString m_text;
    CHBString m_exitNumber;
};

enum ESignPostType {
    SPT_TurnTo,
    SPT_From
};

void getSignPostText(const CGSignPostParser &parser, ESignPostType type, CGSignPostRoadInfo &info, CHBString &text,
                     const CHBString *numberSeparator, const CHBString &nameSeparator, const CHBString &exitSeparator,
                     const CHBString &exitPrefix, const CHBString &exitPostfix) __asm__("FUN_08337450");

#endif
