/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN13CNavSignTextsC1Ev=0x08336e5c _ZN14CGMapSignLabelC2Ev=0x08d4fa50 _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN13CNavSignTextsD1Ev=0x08336e20 _ZTV14CGMapSignLabel=0x09838fa8 _ZN14CGMapSignLabelD2Ev=0x08d4fc48 _ZN14CGMapSignLabelD1Ev=0x08d4fd3c _ZN14CGMapSignLabelD0Ev=0x08d4fe30 */
#pragma interface

#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CHBString.h"

extern const char s_empty[] __asm__("s_09838fcc");
extern const char s_kilometers[] __asm__("s_09838fd0");

class CNavSignTexts {
public:
    CNavSignTexts();
    ~CNavSignTexts();

private:
    int m_0[13];
};

class CGMapSignLabel {
public:
    CGMapSignLabel();
    virtual ~CGMapSignLabel();

private:
    enum { LINES = 3, MAXIMUM_DISTANCE = 0x3fff };

    CHBString m_streetName;
    CHBString m_exitName;
    CHBString m_signs[LINES];
    int m_18;
    CHBString m_1c;
    CHBString m_20;
    CHBString m_24[LINES];
    CHBString m_30[LINES];
    CHBString m_3c[LINES];
    CHBString m_48[LINES];
    unsigned short m_54[LINES];
    int m_5c;
    short m_60;
    int m_64;
    int m_68;
    int m_6c;
    int m_70;
    int m_74;
    int m_78;
    int m_7c;
    int m_80;
    short m_84;
    int m_style;
    CNavSignTexts m_texts;
    char m_c0;
    int m_c4;
    int m_c8;
    int m_cc;
    CHBString m_unit;
    int m_d4;
    int m_distance;
};

CGMapSignLabel::CGMapSignLabel()
    : m_streetName(s_empty), m_exitName(s_empty), m_18(0), m_1c(s_empty), m_20(s_empty), m_5c(0), m_60(0), m_64(0), m_68(-1), m_6c(0),
      m_70(0), m_74(0), m_78(0), m_7c(0), m_80(0), m_84(0), m_style(0), m_c0(0), m_c4(0), m_c8(0), m_cc(0), m_unit(s_kilometers),
      m_d4(0), m_distance(MAXIMUM_DISTANCE)
{
    for (unsigned i = 0; i < LINES; i++) {
        m_3c[i] = CHBString(s_empty);
        m_48[i] = CHBString(s_empty);
        m_54[i] = 0;
        m_24[i] = CHBString(s_empty);
        m_30[i] = CHBString(s_empty);
    }
}

CGMapSignLabel::~CGMapSignLabel()
{
}
