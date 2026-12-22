/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -DCHBSTRING_INLINE_COMPARE_ASSIGN -DCGSIGNPOST_INLINE_ICON_DTOR -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSignPostParser.h"
#include "CHBTrace.h"

class CGMapSignOptions {
public:
    int isPrefixHyphenated() const { return m_flags >> PrefixHyphenShift & 1; }

private:
    enum { PrefixHyphenShift = 10 };

    unsigned m_flags;
};

extern const CHBTraceInfo traceReadFromSignPost __asm__("d_09d0f2d8");
extern const char s_empty[] __asm__("s_09838fcc");
extern const char s_blank[] __asm__("s_09838ff8");
extern const char s_hyphen[] __asm__("s_09838ff4");
extern const char s_turnToSign[] __asm__("s_09839178");
extern const char s_exitDirection[] __asm__("s_098391ac");

int roadIconIndex(const CHBString &country, const CHBString &prefix) __asm__("FUN_09357554");

inline CHBString concat(const CHBString &a, const CHBString &b)
{
    CHBString text(a);
    text += b;
    return text;
}

void readFromSignPost(CHBString *directions, unsigned directionAmount, CHBString &exitNumber, CHBString &roadNumber,
                      const CGSignPostParser &parser, short &iconIndex, int hasPrefix, CHBString &turnToStreet,
                      CHBString &fromStreet, CGMapSignOptions options) __asm__("FUN_08d50918");
void readFromSignPost(CHBString *directions, unsigned directionAmount, CHBString &exitNumber, CHBString &roadNumber,
                      const CGSignPostParser &parser, short &iconIndex, int hasPrefix, CHBString &turnToStreet,
                      CHBString &fromStreet, CGMapSignOptions options)
{
    CHBTrace trace(&traceReadFromSignPost);
    if (directions) {
        for (int i = directionAmount - 1; i >= 0; i--)
            directions[i] = CHBString(s_empty);
    }
    exitNumber = CHBString(s_empty);
    roadNumber = CHBString(s_empty);
    iconIndex = 0;
    turnToStreet = CHBString(s_empty);
    fromStreet = CHBString(s_empty);

    for (int i = 0, direction = 0; i < parser.itemCount(); i++) {
        const CGSignPostItem &item = parser.item(i);
        switch (item.itemType()) {
        case SPIT_StreetName: {
            const CGSignPostRoadIcon icon = item.roadIcon();
            if (item.isTurnTo()) {
                if (trace.isEnabled(8))
                    trace.info(s_turnToSign, icon.m_prefix.c_str(), icon.m_streetNumber.c_str());
                if (item.hasRoadIcon()) {
                    if (roadNumber.length() == 0) {
                        roadNumber = concat(concat(icon.m_streetNumber, CHBString(s_blank)), icon.m_compass);
                        if (hasPrefix) {
                            if (options.isPrefixHyphenated())
                                roadNumber = concat(CHBString(s_hyphen), roadNumber);
                            roadNumber = concat(icon.m_prefix, roadNumber);
                        }
                        iconIndex = roadIconIndex(parser.country(), icon.m_prefix);
                    }
                } else if (turnToStreet.length() == 0) {
                    turnToStreet = CHBString(item.streetName().c_str());
                }
            } else if (!item.hasRoadIcon()) {
                fromStreet = CHBString(item.streetName().c_str());
            }
            break;
        }
        case SPIT_NormalSignPostInfo:
            if (item.isTurnTo()) {
                trace.info(s_exitDirection, direction, item.normalInfo().c_str());
                const int hasSpace = directions && direction < directionAmount;
                if (hasSpace) {
                    directions[direction] = item.normalInfo();
                    direction++;
                }
            }
            break;
        case SPIT_ExitSign:
            if (item.isTurnTo())
                exitNumber = item.exitNumber();
            break;
        }
    }
}
