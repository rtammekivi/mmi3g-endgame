/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN13CNavSignTextsD1Ev=0x08336e20 _ZTV14CGMapSignLabel=0x09838fa8 _ZN14CGMapSignLabelD2Ev=0x08d4fc48 _ZN14CGMapSignLabelD1Ev=0x08d4fd3c _ZN14CGMapSignLabelD0Ev=0x08d4fe30 */
#pragma interface

#include "CHBString.h"

class CNavSignTexts {
public:
    ~CNavSignTexts();

private:
    int m_0[17];
};

class CGMapSignLabel {
public:
    virtual ~CGMapSignLabel();

private:
    enum { LINES = 3 };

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
    int m_54[14];
    CNavSignTexts m_texts;
    CHBString m_d0;
};

CGMapSignLabel::~CGMapSignLabel()
{
}
