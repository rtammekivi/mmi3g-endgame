/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CDDManeuverC1Ev=0x08085636 _ZN14CDDRequestDataC1ER10CHBIStream=0x09173780 */
#include "CHBString.h"

class CHBIStream;

class CDDManeuver {
public:
    CDDManeuver();
    char m_0[16];
};

class CDDRequestData {
public:
    CDDRequestData(CHBIStream &s);

    int m_frame;
    int m_style;
    CDDManeuver m_maneuver;
    char m_distanceBar;
    CHBString m_streetName;
    CHBString m_distanceToManeuver;
    CHBString m_estimatedTimeOfArrive;
    CHBString m_text;
    int m_stateLineIcon;
    int m_line;
    int m_textAttr;
    int m_cursorLine;
    int m_cursorColumn;
    int m_cursorStyle;
    CHBString m_phoneFieldStrength;
};

CHBIStream &operator>>(CHBIStream &s, CDDRequestData &d) __asm__("FUN_09173684");

CDDRequestData::CDDRequestData(CHBIStream &s)
{
    s >> *this;
}
