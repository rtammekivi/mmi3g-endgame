/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV16CTmcEventDetails=0x0957c04c _ZN15CPMsgShmElementC2Ev=0x085bc214 _ZN15CPMsgShmElementD2Ev=0x09051100 _ZN16CTmcEventDetailsC1ERK9CTmcEventRK13CTmcEventTextiih=0x085bc2f8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14CTmcStringListD1Ev=0x0804d4b0 _ZN12CTmcCodeListD1Ev=0x085b0180 */
#include "CPNavStreetIcon.h"
#include "tmcEvents.h"

void *copyBytes(void *dst, const void *src, unsigned size) __asm__("FUN_08049910");

extern const char s_empty[] __asm__("s_0957c198");
extern const char s_sirius[] __asm__("s_0957c19c");
extern const char s_normal[] __asm__("s_0957c1a4");
extern const char s_urgent[] __asm__("s_0957c1ac");
extern const char s_eMotorway[] __asm__("s_0957c1b4");
extern const char s_us[] __asm__("s_0957c1c0");
extern const char s_motorway[] __asm__("s_0957c1c4");
extern const char s_firstClassRoad[] __asm__("s_0957c1d0");
extern const char s_secondClassRoad[] __asm__("s_0957c1e0");
extern const char s_thirdClassRoad[] __asm__("s_0957c1f4");
extern const char s_invalidRoad[] __asm__("s_0957c204");
extern const char s_AD[] __asm__("s_0957c210");
extern const char s_AT[] __asm__("s_0957c214");
extern const char s_BE[] __asm__("s_0957c218");
extern const char s_DK[] __asm__("s_0957c21c");
extern const char s_FR[] __asm__("s_0957c220");
extern const char s_DE[] __asm__("s_0957c224");
extern const char s_GB[] __asm__("s_0957c228");
extern const char s_IE[] __asm__("s_0957c22c");
extern const char s_IT[] __asm__("s_0957c230");
extern const char s_LI[] __asm__("s_0957c234");
extern const char s_LU[] __asm__("s_0957c238");
extern const char s_NL[] __asm__("s_0957c23c");
extern const char s_NO[] __asm__("s_0957c240");
extern const char s_PT[] __asm__("s_0957c244");
extern const char s_ES[] __asm__("s_0957c248");
extern const char s_CH[] __asm__("s_0957c24c");
extern const char s_SE[] __asm__("s_0957c250");
extern const char s_VA[] __asm__("s_0957c254");
extern const char s_CZ[] __asm__("s_0957c258");
extern const char s_FI[] __asm__("s_0957c25c");

inline unsigned short swapBytes(unsigned short value)
{
    return value << 8 | value >> 8;
}

CTmcEventDetails::CTmcEventDetails(const CTmcEvent &event, const CTmcEventText &text, int flags, int navValid,
                                   unsigned char variantCode)
{
    int variant = variantCode;
    m_4 = event.id();
    m_8 = 0;
    m_12 = event.firstDirection();
    m_16 = event.secondDirection();
    m_20 = text.lines();
    m_52 = event.isOnRoute();
    for (int i = 0; i < text.icons().m_count; i++)
        m_36.append(text.iconId(i));
    m_56 = event.isOppositeDirection();
    m_60 = 0;
    if (event.stretches().m_count) {
        m_60 = 1;
        m_68 = event.stretches()[0].m_end;
        m_64 = event.stretches()[0].m_begin;
    }
    m_72 = event.length();
    m_76 = event.distance();
    m_80 = flags;
    m_84 = event.beginLocation();
    m_88 = event.endLocation();
    if (event.phrases()[0].m_code > 69 && event.phrases()[0].m_code <= 76)
        m_92 = 0;
    else
        m_92 = event.averageSpeed();
    m_96 = event.length();
    m_100 = 0;
    if (navValid && m_52) {
        m_104 = event.distance();
        m_108 = event.distance();
        switch (event.roadClass()) {
        case 0:
        case 1:
            m_104 += 30000;
            m_108 += 2000;
            break;
        case 2:
            m_104 += 10000;
            m_108 += 1000;
            break;
        case 3:
            m_104 += 1000;
            m_108 += 300;
            break;
        }
    } else {
        m_104 = 0;
        m_108 = 0;
    }
    int sirius;
    if ((sirius = (event.providerName() == s_empty || event.providerName() == (const char *)0) && variant == 2))
        m_112 = s_sirius;
    else
        m_112 = event.providerName();
    m_116 = event.receptionInfo().m_lastReceived;
    m_124 = event.hasLocationText();
    if (m_124)
        m_120 = event.locationText();
    else
        m_120 = event.areaName();
    if (event.quantifiers().m_count == 1)
        m_140 = 1;
    else
        m_140 = 0;
    m_132 = event.roadNumber();
    if (variant == 2)
        m_132 = event.roadName();
    if (event.quantifiers().m_count)
        m_144 = event.quantifiers()[0].m_code;
    m_148 = s_normal;
    if (event.isUrgent())
        m_148 = s_urgent;
    m_152 = event.countryCode() >> 8;
    for (int i = 0; i < event.phrases().m_count; i++)
        m_160.append(event.phrases()[i].m_code);
    if (m_52)
        m_180 = event.distance() - event.distanceToEnd();
    else
        m_180 = 0;
    unsigned short code = swapBytes(event.countryCode());
    char countryText[3];
    copyBytes(countryText, &code, 2);
    countryText[2] = 0;
    CHBString state(s_empty);
    if (variant == 2)
        state = event.areaName().left(2);
    int roadType;
    switch (event.roadClass()) {
    case 0:
        roadType = 6;
        m_156 = s_eMotorway;
        break;
    case 1:
        if (variant == 2) {
            int inUs = state == s_us;
            roadType = inUs ? 2 : 11;
        } else
            roadType = 2;
        m_156 = s_motorway;
        break;
    case 2:
        roadType = variant == 2 ? 2 : 4;
        m_156 = s_firstClassRoad;
        break;
    case 3:
        roadType = variant == 2 ? 10 : 8;
        m_156 = s_secondClassRoad;
        break;
    case 4:
        roadType = 9;
        m_156 = s_thirdClassRoad;
        break;
    default:
        roadType = 1;
        m_156 = s_invalidRoad;
        break;
    }
    CHBString country(countryText);
    if (m_132.length() != 0) {
        if (country == s_AD) {
            if (event.roadClass() == 1)
                m_8 = 112;
            else if (event.roadClass() == 2)
                m_8 = 113;
            else
                m_8 = 0;
        } else if (country == s_AT) {
            if (event.roadClass() == 1)
                m_8 = 98;
            else if (event.roadClass() == 2)
                m_8 = 99;
            else if (event.roadClass() == 3)
                m_8 = 100;
            else
                m_8 = 0;
        } else if (country == s_BE) {
            if (event.roadClass() == 1)
                m_8 = 68;
            else if (event.roadClass() == 2)
                m_8 = 69;
            else if (event.roadClass() == 3)
                m_8 = 69;
            else if (event.roadClass() == 4)
                m_8 = 70;
            else
                m_8 = 0;
        } else if (country == s_DK) {
            if (event.roadClass() == 1)
                m_8 = 75;
            else if (event.roadClass() == 2)
                m_8 = 76;
            else if (event.roadClass() == 3)
                m_8 = 69;
            else
                m_8 = 0;
        } else if (country == s_FR) {
            if (event.roadClass() == 1)
                m_8 = 80;
            else if (event.roadClass() == 2)
                m_8 = 81;
            else
                m_8 = 0;
        } else if (country == s_DE) {
            if (event.roadClass() == 1)
                m_8 = 65;
            else if (event.roadClass() == 2)
                m_8 = 66;
            else
                m_8 = 0;
        } else if (country == s_GB) {
            if (event.roadClass() == 1)
                m_8 = 77;
            else if (event.roadClass() == 2)
                m_8 = 78;
            else if (event.roadClass() == 3)
                m_8 = 116;
            else
                m_8 = 0;
        } else if (country == s_IE) {
            if (event.roadClass() == 1)
                m_8 = 114;
            else if (event.roadClass() == 2)
                m_8 = 115;
            else if (event.roadClass() == 3)
                m_8 = 116;
            else
                m_8 = 0;
        } else if (country == s_IT) {
            if (event.roadClass() == 1)
                m_8 = 83;
            else if (event.roadClass() == 2)
                m_8 = 84;
            else
                m_8 = 0;
        } else if (country == s_LI) {
            if (event.roadClass() == 1)
                m_8 = 100;
            else
                m_8 = 0;
        } else if (country == s_LU) {
            if (event.roadClass() == 1)
                m_8 = 85;
            else if (event.roadClass() == 2)
                m_8 = 86;
            else if (event.roadClass() == 3)
                m_8 = 87;
            else
                m_8 = 0;
        } else if (country == s_NL) {
            if (event.roadClass() == 1)
                m_8 = 89;
            else if (event.roadClass() == 2)
                m_8 = 90;
            else
                m_8 = 0;
        } else if (country == s_NO) {
            if (event.roadClass() == 1)
                m_8 = 117;
            else if (event.roadClass() == 2)
                m_8 = 118;
            else if (event.roadClass() == 3)
                m_8 = 119;
            else
                m_8 = 0;
        } else if (country == s_PT) {
            if (event.roadClass() == 1)
                m_8 = 109;
            else if (event.roadClass() == 2)
                m_8 = 110;
            else if (event.roadClass() == 3)
                m_8 = 111;
            else
                m_8 = 0;
        } else if (country == s_ES) {
            if (event.roadClass() == 1)
                m_8 = 107;
            else if (event.roadClass() == 2)
                m_8 = 108;
            else if (event.roadClass() == 3)
                m_8 = 106;
            else
                m_8 = 0;
        } else if (country == s_CH) {
            if (event.roadClass() == 1)
                m_8 = 104;
            else if (event.roadClass() == 2)
                m_8 = 105;
            else if (event.roadClass() == 3)
                m_8 = 103;
            else
                m_8 = 0;
        } else if (country == s_SE) {
            if (event.roadClass() == 1)
                m_8 = 101;
            else if (event.roadClass() == 2)
                m_8 = 102;
            else
                m_8 = 0;
        } else if (country == s_VA) {
            if (event.roadClass() == 1)
                m_8 = 83;
            else if (event.roadClass() == 2)
                m_8 = 84;
            else
                m_8 = 0;
        } else if (country == s_CZ) {
            if (event.roadClass() == 1)
                m_8 = 246;
            else if (event.roadClass() == 2)
                m_8 = 252;
            else if (event.roadClass() == 3)
                m_8 = 252;
            else
                m_8 = 0;
        } else if (country == s_FI) {
            if (event.roadClass() == 1)
                m_8 = 120;
            else if (event.roadClass() == 2)
                m_8 = 121;
            else if (event.roadClass() == 3)
                m_8 = 122;
            else
                m_8 = 0;
        } else {
            m_8 = CPNavStreetIcon::calculateStreetIconId(m_120, country, state, roadType, 0, 0);
        }
    } else {
        m_8 = 0;
    }
}
