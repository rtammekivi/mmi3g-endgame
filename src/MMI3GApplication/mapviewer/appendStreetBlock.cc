/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -DCHBSTRING_INLINE_COMPARE_ASSIGN -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStreetBlock __asm__("d_09d0f2c0");
extern const char s_lengths[] __asm__("s_098391c8");
extern const char s_strings[] __asm__("s_098391ec");
extern const char s_removeTurnToStreet[] __asm__("s_09839200");
extern const char s_removeCurrentStreet[] __asm__("s_09839234");
extern const char s_clear[] __asm__("s_09839268");
extern const char s_blankBefore[] __asm__("s_0983928c");
extern const char s_slashBefore[] __asm__("s_098392ac");
extern const char s_result[] __asm__("s_098392d0");
extern const char s_empty[] __asm__("s_09838fcc");
extern const char s_blank[] __asm__("s_09838ff8");
extern const char s_slash[] __asm__("s_098392cc");

enum { TRACE_INFO = 8 };

struct CGStreetBlock {
    enum Type { TURN_TO_STREET = 3 };
    enum Flag {
        BLANK_BEFORE = 1,
        SLASH_BEFORE = 2,
        CLEAR_IF_AVAILABLE = 3,
        REMOVE_TURN_TO_STREET_IF_AVAILABLE = 4,
        REMOVE_CURRENT_STREET_IF_AVAILABLE = 5,
        FINISH_IF_AVAILABLE = 6
    };

    int m_type;
    int m_4[3];
    unsigned m_flags;

    int isSet(Flag flag) const { return m_flags >> flag & 1; }
};

inline CHBString concat(const CHBString &a, const CHBString &b)
{
    CHBString s(a);
    s += b;
    return s;
}

inline void appendText(CHBString &text, const CHBString &s)
{
    if (!s.isEmpty())
        text += s;
}

int appendStreetBlock(CHBString &text, const CGStreetBlock &block, const CHBString &street, int &turnToLength,
                      int &turnToPosition, int &currentLength) __asm__("FUN_08d50e0c");

int appendStreetBlock(CHBString &text, const CGStreetBlock &block, const CHBString &street, int &turnToLength,
                      int &turnToPosition, int &currentLength)
{
    CHBTrace trace(&traceStreetBlock);
    trace.info(s_lengths, turnToLength, currentLength);
    if (trace.isEnabled(TRACE_INFO))
        trace.info(s_strings, text.c_str(), street.c_str());

    if (block.m_type == CGStreetBlock::TURN_TO_STREET)
        turnToPosition = text.length();

    int finished = 0;
    if (block.isSet(CGStreetBlock::REMOVE_TURN_TO_STREET_IF_AVAILABLE) && street.length() && turnToLength > 0) {
        trace.info(s_removeTurnToStreet);
        text = concat(text.left(turnToPosition), text.mid(text.length() - (turnToLength + turnToPosition)));
        turnToPosition = 0;
        turnToLength = 0;
    }
    if (block.isSet(CGStreetBlock::REMOVE_CURRENT_STREET_IF_AVAILABLE) && street.length() && currentLength > 0) {
        trace.info(s_removeCurrentStreet);
        text = text.mid(text.length() - currentLength);
        currentLength = 0;
    }
    if (block.isSet(CGStreetBlock::CLEAR_IF_AVAILABLE) && street.length()) {
        trace.info(s_clear);
        text = CHBString(s_empty);
    }
    if (block.isSet(CGStreetBlock::BLANK_BEFORE) && !text.isEmpty()) {
        trace.info(s_blankBefore);
        appendText(text, s_blank);
    }
    if (block.isSet(CGStreetBlock::SLASH_BEFORE) && !text.isEmpty()) {
        trace.info(s_slashBefore);
        appendText(text, s_slash);
    }
    appendText(text, street);
    if (block.isSet(CGStreetBlock::FINISH_IF_AVAILABLE) && !text.isEmpty())
        finished = 1;

    trace.info(s_result, turnToLength, currentLength, finished);
    if (trace.isEnabled(TRACE_INFO))
        trace.info(s_strings, text.c_str(), street.c_str());
    return finished;
}
