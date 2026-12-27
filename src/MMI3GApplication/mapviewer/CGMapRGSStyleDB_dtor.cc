/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN11CIconFinderD1Ev=0x08d1c43c _ZN8CIconKeyD1Ev=0x08d1c1fc _ZN14CGMapSignFontsD1Ev=0x080bbea8 _ZN15CGMapRGSStyleDBD2Ev=0x08d551ac _ZN15CGMapRGSStyleDBD1Ev=0x08d55240 _ZN15CGMapRGSStyleDBD0Ev=0x08d552d4 _ZTV15CGMapRGSStyleDB=0x0983992c _ZdlPv=0x0807e414 */
#pragma interface

class CGMapArrowStyle;
class CGMapManeuverBitmap;
class CGMapOverlapBitmap;
class CGMapSignLine;
class CGMapSignPart;
class CGMapStyleConfiguration;

class CIconFinder {
public:
    ~CIconFinder();

private:
    int m_0[2];
};

class CIconKey {
public:
    ~CIconKey();

private:
    int m_0[3];
};

class CGMapSignFonts {
public:
    ~CGMapSignFonts();

private:
    int m_0[4];
};

struct CGMapRectPoint {
    ~CGMapRectPoint() {}

    int m_x;
    int m_y;
};

struct CGMapRect {
    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

class CGMapStyleProvider;

class CGMapRGSStyleDB {
public:
    virtual ~CGMapRGSStyleDB();

private:
    CGMapStyleProvider *m_provider;
    CIconFinder m_finder;
    CIconKey m_key;
    const CGMapRect *m_currentStreet;
    const CGMapRect *m_distance;
    const CGMapRect *m_distanceRects[2];
    const CGMapRect *m_direction;
    const int *m_directionIndices;
    unsigned m_directionIndexAmount;
    const CGMapArrowStyle *m_directionArrow;
    const int *m_smallHeader;
    const CGMapManeuverBitmap *m_smallBitmaps;
    unsigned m_smallBitmapAmount;
    CGMapSignFonts m_fonts;
    int m_isCommaPreferred;
    unsigned char m_bargraph;
    CGMapRect m_signArea;
    CGMapRectPoint m_barOffsets[2];
    unsigned short m_barBackground;
    CGMapRectPoint m_barBackgroundPosition;
    const int *m_barImages;
    unsigned m_barImageAmount;
    const CGMapSignLine *m_currentLine;
    const CGMapSignPart *m_currentParts;
    unsigned m_currentPartAmount;
    const CGMapSignLine *m_turnToLines;
    unsigned m_turnToLineAmount;
    const CGMapSignPart *m_turnToParts;
    unsigned m_turnToPartAmount;
    const CGMapRect *m_turnToStreetRect;
    const CGMapRect *m_currentStreetRect;
    const CGMapRect *m_restTime;
    const CGMapRect *m_restDistance;
    const CGMapRect *m_airDistance;
    const CGMapRect *m_speedLimit;
    const CGMapOverlapBitmap *m_overlapBitmaps;
    unsigned m_overlapBitmapAmount;
    const CGMapStyleConfiguration *m_configurations;
    unsigned m_configurationAmount;
    unsigned char m_configuration;
    int m_isConfigurationSet;
    const CGMapRect *m_transparentRects;
    unsigned m_transparentRectAmount;
};

CGMapRGSStyleDB::~CGMapRGSStyleDB()
{
    m_smallBitmaps = 0;
    m_barImages = 0;
    m_currentLine = 0;
    m_currentParts = 0;
    m_turnToLines = 0;
    m_turnToParts = 0;
    m_turnToStreetRect = 0;
    m_currentStreetRect = 0;
    m_restTime = 0;
    m_currentStreet = 0;
    m_distance = 0;
    m_direction = 0;
    m_directionIndices = 0;
    m_directionArrow = 0;
    m_smallHeader = 0;
    m_smallBitmaps = 0;
    m_restDistance = 0;
    m_airDistance = 0;
    m_overlapBitmaps = 0;
    m_configurations = 0;
    m_distanceRects[0] = 0;
    m_distanceRects[1] = 0;
    m_transparentRects = 0;
    m_speedLimit = 0;
}
