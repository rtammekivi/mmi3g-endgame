/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -DCHBSTRING_INLINE_COMPARE_ASSIGN -DCGSIGNPOST_INLINE_ICON_DTOR -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSignPostParser.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceReadSignTexts __asm__("d_09d0f2f0");
extern const char s_empty[] __asm__("s_09838fcc");
extern const char s_streetName[] __asm__("s_09838fd4");
extern const char s_roadIcon[] __asm__("s_09838fe8");
extern const char s_hyphen[] __asm__("s_09838ff4");
extern const char s_blank[] __asm__("s_09838ff8");
extern const char s_signType[] __asm__("s_09838ffc");
extern const char s_normalInfo[] __asm__("s_09839010");
extern const char s_exitDirection[] __asm__("s_0983902c");
extern const char s_exitSign[] __asm__("s_09839044");
extern const char s_notHandled[] __asm__("s_09839058");
extern const char s_fromSignType[] __asm__("s_0983906c");
extern const char s_valid[] __asm__("s_09839080");
extern const char s_invalid[] __asm__("s_09839088");
extern const char s_firstSignType[] __asm__("s_09839090");
extern const char s_secondSignType[] __asm__("s_098390b4");
extern const char s_thirdSignType[] __asm__("s_098390d8");
extern const char s_firstDirection[] __asm__("s_098390fc");
extern const char s_secondDirection[] __asm__("s_09839118");
extern const char s_thirdDirection[] __asm__("s_09839134");

int roadIconIndex(const CHBString &country, const CHBString &prefix) __asm__("FUN_09357554");

inline CHBString concat(const CHBString &a, const CHBString &b)
{
    CHBString text(a);
    text += b;
    return text;
}

void readSignTexts(const CGSignPostParser &parser, unsigned &directionAmount, CHBString *directions, CHBString &exitNumber,
                   unsigned &signAmount, unsigned short *signTypes, CHBString *signTexts, CHBString *streetNumbers, CHBString *texts,
                   CHBString *prefixes, CHBString &streetName, unsigned short &fromSignType, int hasPrefix, int hasCompass) __asm__("FUN_08d4ffc0");
void readSignTexts(const CGSignPostParser &parser, unsigned &directionAmount, CHBString *directions, CHBString &exitNumber,
                   unsigned &signAmount, unsigned short *signTypes, CHBString *signTexts, CHBString *streetNumbers, CHBString *texts,
                   CHBString *prefixes, CHBString &streetName, unsigned short &fromSignType, int hasPrefix, int hasCompass)
{
    CHBTrace trace(&traceReadSignTexts);
    const unsigned maximumDirections = directionAmount;
    const unsigned maximumSigns = signAmount;
    directionAmount = 0;
    exitNumber = CHBString(s_empty);
    signAmount = 0;
    streetName = CHBString(s_empty);
    fromSignType = 0;

    int isFromFound = 0;
    for (int i = 0; i < parser.itemCount(); i++) {
        const CGSignPostItem &item = parser.item(i);
        if (item.isTurnTo()) {
            const ESignPostItemType type = item.itemType();
            switch (type) {
            case SPIT_StreetName:
                trace.info(s_streetName, item.streetName().c_str());
                if (item.hasRoadIcon()) {
                    trace.info(s_roadIcon);
                    const CGSignPostRoadIcon icon = item.roadIcon();
                    if (signAmount < maximumSigns) {
                        const int hasTexts = signTypes && signTexts;
                        if (hasTexts) {
                            const unsigned short signType = roadIconIndex(parser.country(), icon.m_prefix);
                            signTypes[signAmount] = signType;
                            signTexts[signAmount] = icon.m_streetNumber;
                            if (texts) {
                                texts[signAmount] = CHBString(s_empty);
                                prefixes[signAmount] = CHBString(s_empty);
                                if (icon.m_prefix.length()) {
                                    prefixes[signAmount] = icon.m_prefix;
                                    texts[signAmount] = concat(icon.m_prefix, CHBString(s_hyphen));
                                }
                                texts[signAmount] = concat(texts[signAmount], signTexts[signAmount]);
                                if (icon.m_compass.length())
                                    texts[signAmount] = concat(concat(texts[signAmount], CHBString(s_blank)), icon.m_compass);
                            }
                            if (hasCompass)
                                signTexts[signAmount] = concat(concat(signTexts[signAmount], CHBString(s_blank)), icon.m_compass);
                            if (hasPrefix)
                                signTexts[signAmount] = concat(icon.m_prefix, signTexts[signAmount]);
                            if (streetNumbers)
                                streetNumbers[signAmount] = icon.m_streetNumber;
                            trace.info(s_signType, signAmount, signTexts[signAmount].c_str());
                            signAmount++;
                        }
                    }
                } else if (streetName.length() == 0) {
                    streetName = CHBString(item.streetName().c_str());
                }
                break;
            case SPIT_NormalSignPostInfo: {
                trace.info(s_normalInfo, item.normalInfo().c_str());
                const int hasSpace = directionAmount < maximumDirections && directions;
                if (hasSpace) {
                    directions[directionAmount] = item.normalInfo();
                    trace.info(s_exitDirection, directionAmount, directions[directionAmount].c_str());
                    directionAmount++;
                }
                break;
            }
            case SPIT_ExitSign:
                trace.info(s_exitSign, item.exitNumber().c_str());
                exitNumber = item.exitNumber();
                break;
            default:
                trace.info(s_notHandled, type);
                break;
            }
        } else {
            const ESignPostItemType type = item.itemType();
            switch (type) {
            case SPIT_StreetName:
                if (item.hasRoadIcon()) {
                    const CGSignPostRoadIcon icon = item.roadIcon();
                    if (!isFromFound) {
                        fromSignType = roadIconIndex(parser.country(), icon.m_prefix);
                        isFromFound = 1;
                    }
                }
                break;
            default:
                trace.info(s_notHandled, type);
                break;
            }
        }
    }
    trace.info(s_fromSignType, fromSignType);
    const int hasSigns = signTypes && signTexts;
    if (hasSigns) {
        trace.info(s_firstSignType, signAmount > 0 ? s_valid : s_invalid, signTypes[0], signTexts[0].c_str());
        trace.info(s_secondSignType, signAmount > 1 ? s_valid : s_invalid, signTypes[1], signTexts[1].c_str());
        trace.info(s_thirdSignType, signAmount > 2 ? s_valid : s_invalid, signTypes[2], signTexts[2].c_str());
    }
    if (directions) {
        trace.info(s_firstDirection, directionAmount > 0 ? s_valid : s_invalid, directions[0].c_str());
        trace.info(s_secondDirection, directionAmount > 1 ? s_valid : s_invalid, directions[1].c_str());
        trace.info(s_thirdDirection, directionAmount > 2 ? s_valid : s_invalid, directions[2].c_str());
    }
}
