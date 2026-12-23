/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN16CGManeuverStreetC1Ev=0x08d57904 */
struct CGManeuverStreet {
    CGManeuverStreet();

    unsigned short m_firstNode;
    unsigned short m_lastNode;
    int m_segment;
    int m_segmentTile;
    unsigned short m_c;
    unsigned short m_e;
    unsigned short m_10;
    unsigned char m_streetType;
    unsigned short m_14;
    unsigned short m_angle;
    int m_isRepeated;
    unsigned short m_1c;
    unsigned m_1e_0 : 1;
    unsigned m_1e_1 : 1;
    unsigned m_1e_2 : 1;
    unsigned m_1e_3 : 1;
    unsigned m_1e_4 : 1;
    unsigned m_1e_5 : 11;
    int m_flags;
};

CGManeuverStreet::CGManeuverStreet()
    : m_firstNode(0), m_lastNode(0), m_segment(0), m_segmentTile(0), m_c(0), m_e(0), m_10(0), m_streetType(0), m_14(0xffff),
      m_angle(0xffff), m_isRepeated(0), m_1c(0x100), m_1e_0(0), m_1e_1(0), m_1e_2(0), m_1e_3(0), m_1e_4(1), m_flags(0)
{
}
