#ifndef CGMANEUVERDESCRIPTION_H
#define CGMANEUVERDESCRIPTION_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"
#include "CGManeuverElement.h"
#include "CGSignPostItem.h"

class CMostPayload;

struct CGSignPostText {
    CGSignPostText(int type, const CHBString &text);

    int m_type;
    CHBString m_text;
};

class CGSignPostTexts {
public:
    CGSignPostTexts &append(const CGSignPostText &text) __asm__("FUN_08341788");

    int m_0[5];
    unsigned short m_maneuver;
};

class CGManeuverElements {
public:
    CGManeuverElements &append(const CGManeuverElement &element) __asm__("FUN_083403f0");

private:
    int m_0[6];
};

struct CGManeuverDescription {
    CGManeuverDescription();
    ~CGManeuverDescription();

    CGManeuverElements m_elements;
    CGSignPostTexts m_signs;
    int m_distance;
    unsigned short m_id;
};

class CGManeuverDescriptions {
public:
    int count() const { return m_count; }
    const CGManeuverDescription &operator[](int index) const __asm__("FUN_080c0d7c");
    void clear() __asm__("FUN_08d2fcd8");
    void append(const CGManeuverDescription &description) __asm__("FUN_08d2fd14");
    CGManeuverDescription &last() __asm__("FUN_08d2fcc0");
    int hasTurnToSign(unsigned short maneuver) const __asm__("FUN_08d2fbe4");
    void read(const unsigned char *data, unsigned size) __asm__("FUN_08d2fd30");
    void read(const CMostPayload &payload) __asm__("FUN_08d30138");

private:
    int m_count;
};

#endif
