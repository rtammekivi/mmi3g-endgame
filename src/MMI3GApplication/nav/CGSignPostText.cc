/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 _ZN18CGSignPostRoadIconC1Ev=0x08336b2c _ZN18CGSignPostRoadIconD1Ev=0x08336b4c _ZN18CGSignPostRoadInfoC1Ev=0x08336c28 _ZN18CGSignPostRoadInfoD1Ev=0x08336cb0 */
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

void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char sourceFile[] __asm__("s_0948aa70");
extern const char unhandledType[] __asm__("s_0948aa88");

static inline int isEmpty(const CHBString &text)
{
    return text.length() == 0;
}

void getSignPostText(const CGSignPostParser &parser, ESignPostType type, CGSignPostRoadInfo &info, CHBString &text,
                     const CHBString *numberSeparator, const CHBString &nameSeparator, const CHBString &exitSeparator,
                     const CHBString &exitPrefix, const CHBString &exitPostfix) __asm__("FUN_08337450");
void getSignPostText(const CGSignPostParser &parser, ESignPostType type, CGSignPostRoadInfo &info, CHBString &text,
                     const CHBString *numberSeparator, const CHBString &nameSeparator, const CHBString &exitSeparator,
                     const CHBString &exitPrefix, const CHBString &exitPostfix)
{
    info = CGSignPostRoadInfo();
    text.truncate(0);
    info.m_country = parser.country();
    info.m_roadType = RT_Undefined;
    int hasNumber = 0;
    int hasExitNumber = 0;
    int hasNormalInfo = 0;
    int hasStreetName = 0;
    int hasLocalName = 0;
    int hasRoadIcon = 0;
    CHBString streetNumber;
    CHBString streetName;
    CHBString localName;
    CHBString normalInfo;
    CHBString iconText;
    CHBString exitNumber;
    int count = parser.itemCount();
    for (int i = 0; i < count; i++) {
        if ((parser.item(i).isTurnTo() && type == SPT_TurnTo) || (parser.item(i).isFrom() && type == SPT_From)) {
            if (!hasNumber && parser.item(i).itemType() == SPIT_StreetName && parser.item(i).roadType() != RT_Undefined) {
                hasNumber = 1;
                streetNumber = parser.item(i).streetName();
                info.m_roadType = parser.item(i).roadType();
                if (parser.item(i).hasRoadIcon()) {
                    hasRoadIcon = 1;
                    info.m_state = parser.item(i).roadIcon().m_state;
                    info.m_streetNumber = parser.item(i).roadIcon().m_streetNumber;
                    info.m_suffix = parser.item(i).roadIcon().m_suffix;
                    iconText = parser.item(i).roadIcon().m_prefix + parser.item(i).roadIcon().m_streetNumber +
                             parser.item(i).roadIcon().m_postfix;
                }
            }
            if (!hasStreetName && !parser.item(i).hasRoadIcon() && parser.item(i).itemType() == SPIT_StreetName &&
                parser.item(i).roadType() == RT_LocalRoad) {
                streetName = parser.item(i).streetName();
                hasStreetName = !isEmpty(streetName);
            }
            if (!hasLocalName && !parser.item(i).hasRoadIcon() && parser.item(i).itemType() == SPIT_StreetName &&
                parser.item(i).roadType() == RT_RegionalRoad) {
                localName = parser.item(i).streetName();
                hasLocalName = !isEmpty(localName);
            }
            if (!hasNormalInfo && parser.item(i).itemType() == SPIT_NormalSignPostInfo) {
                normalInfo = parser.item(i).normalInfo();
                hasNormalInfo = !isEmpty(normalInfo);
            }
            if (!hasExitNumber && parser.item(i).itemType() == SPIT_ExitSign) {
                exitNumber = parser.item(i).exitNumber();
                info.m_exitNumber = parser.item(i).exitNumber();
                hasExitNumber = !isEmpty(info.m_exitNumber);
            }
        }
    }
    switch (type) {
    case SPT_TurnTo:
        if (hasRoadIcon) {
            if (isEmpty(normalInfo)) {
                info.m_text = streetName;
                text = iconText;
                if (!isEmpty(streetName))
                    text.append(*numberSeparator + streetName);
            } else {
                info.m_text = normalInfo;
                text = iconText + nameSeparator + normalInfo;
            }
        } else if (!isEmpty(normalInfo)) {
            info.m_text = normalInfo;
            text = normalInfo;
        } else if (!isEmpty(streetName) && !isEmpty(localName)) {
            info.m_text = streetName;
            text = streetName;
        } else {
            info.m_text = streetNumber;
            text = streetNumber;
        }
        if (!isEmpty(exitNumber)) {
            if (!isEmpty(text))
                text.append(exitSeparator);
            text.append(exitPrefix + exitNumber + exitPostfix);
        }
        break;
    case SPT_From:
        if (hasRoadIcon) {
            info.m_text = streetName;
            text = iconText;
            if (!isEmpty(text) && !isEmpty(streetName))
                text.append(*numberSeparator);
            text.append(streetName);
        } else if (!isEmpty(streetName) && !isEmpty(localName)) {
            info.m_text = localName + *numberSeparator + streetName;
            text = localName + *numberSeparator + streetName;
        } else {
            info.m_text = streetNumber;
            text = streetNumber;
        }
        break;
    default:
        hbFatal(953, sourceFile, unhandledType);
        break;
    }
}
