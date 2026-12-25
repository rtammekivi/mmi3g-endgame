#ifndef MAPVIEWER_SIGNTEXTBLOCKS_H
#define MAPVIEWER_SIGNTEXTBLOCKS_H

#include "CHBString.h"

class CGSignPostParser;

class CGMapSignOptions {
public:
    CGMapSignOptions() : m_flags(0) {}
    void setPrefixHyphenated() { m_flags = 1 << PrefixHyphenShift; }
    operator int() const { return m_flags; }
    int isPrefixHyphenated() const { return m_flags >> PrefixHyphenShift & 1; }

private:
    enum { PrefixHyphenShift = 10 };

    unsigned m_flags;
};

struct CGStreetBlock {
    enum Type {
        CURRENT_SIGN = 0,
        CURRENT_STREET = 2,
        TURN_TO_STREET = 3,
        DIRECTION = 5,
        DIRECTION_1 = 6,
        DIRECTION_2 = 7,
        DIRECTION_3 = 8,
        DIRECTION_4 = 9,
        DIRECTION_5 = 10,
        EXIT_NUMBER = 11,
        TURN_TO_SIGN = 12,
        SIGN_POST_FROM_STREET = 16,
        SIGN_POST_TURN_TO_STREET = 17
    };
    enum Flag {
        APPEND = 0,
        BLANK_BEFORE = 1,
        SLASH_BEFORE = 2,
        CLEAR_IF_AVAILABLE = 3,
        REMOVE_TURN_TO_STREET_IF_AVAILABLE = 4,
        REMOVE_CURRENT_STREET_IF_AVAILABLE = 5,
        FINISH_IF_AVAILABLE = 6,
        ONLY_WITHOUT_DIRECTION = 9,
        HYPHENATED = 10
    };

    int m_type;
    int m_4[3];
    unsigned m_flags;

    int isSet(const Flag flag) const { return m_flags >> flag & 1; }
    int isClear(const Flag flag) const { return (m_flags >> flag & 1) == 0; }
};

inline CHBString concat(const CHBString &a, const CHBString &b)
{
    CHBString s(a);
    s += b;
    return s;
}

void readFromSignPost(CHBString *directions, unsigned directionAmount, CHBString &exitNumber, CHBString &roadNumber,
                      const CGSignPostParser &parser, short &iconIndex, int hasPrefix, CHBString &turnToStreet,
                      CHBString &fromStreet, CGMapSignOptions options) __asm__("FUN_08d50918");
int appendStreetBlock(CHBString &text, const CGStreetBlock &block, const CHBString &street, int &turnToLength,
                      int &turnToPosition, int &currentLength) __asm__("FUN_08d50e0c");

#endif
