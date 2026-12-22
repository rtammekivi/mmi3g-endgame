/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: sprintf=0x0804bf58 */
#pragma interface

extern "C" int sprintf(char *text, const char *format, ...);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_transparencyRectsOld[] __asm__("s_09839a1c");
extern const char s_transparentRects[] __asm__("s_09839a30");
extern const char s_distance[] __asm__("s_09839a44");
extern const char s_currentStreet[] __asm__("s_09839a50");
extern const char s_direction[] __asm__("s_09839a60");
extern const char s_directionIndices[] __asm__("s_09839a6c");
extern const char s_preferDotOrComma[] __asm__("s_09839a80");
extern const char s_restTime[] __asm__("s_09839a94");
extern const char s_restDistance[] __asm__("s_09839aa0");
extern const char s_airDistance[] __asm__("s_09839aac");
extern const char s_speedLimitRect[] __asm__("s_09839ab4");
extern const char s_directionArrow[] __asm__("s_09839ac4");
extern const char s_turnToStreet[] __asm__("s_09839ad4");
extern const char s_currentStreetBlock[] __asm__("s_09839ae4");
extern const char s_currentStreetParts[] __asm__("s_09839af8");
extern const char s_overlapBitmap[] __asm__("s_09839b0c");
extern const char s_smallManeuver[] __asm__("s_09839b1c");
extern const char s_turnToStreetBlock[] __asm__("s_09839b28");
extern const char s_distanceRect0[] __asm__("s_09839b3c");
extern const char s_distanceRect1[] __asm__("s_09839b4c");
extern const char s_turnToStreetParts[] __asm__("s_09839b5c");
extern const char s_font[] __asm__("s_09839b70");
extern const char s_bargraph[] __asm__("s_09839b78");
extern const char s_barBitmaps[] __asm__("s_09839b84");
extern const char s_configurationChange[] __asm__("s_09839b90");
extern const char s_file[] __asm__("s_09839a04");

struct CGMapRectPoint {
    CGMapRectPoint(int x, int y) : m_x(x), m_y(y) {}
    ~CGMapRectPoint() {}
    CGMapRectPoint &operator=(const CGMapRectPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct CGMapRect {
    int m_0[4];
};

struct CGMapFontEntry {
    unsigned short m_size;
    int m_style;
    int m_spacing;
    const void *m_data;
};

class CGMapFont;

CGMapFont *loadFont(const void *data, unsigned short size, int style, int spacing) __asm__("FUN_08cfd888");

struct CGMapStyleConfiguration {
    unsigned m_state;
    unsigned m_mask;
    unsigned m_index;
};

struct CGMapOverlapBitmap {
    int m_0[3];
};

struct CGMapManeuverBitmap {
    int m_0[3];
};

struct CGMapSignLine {
    int m_0[19];
};

struct CGMapSignPart;
struct CGMapArrowStyle;

class CIconKey {
public:
    void set(const char *name, int part) __asm__("FUN_08d1c220");

private:
    int m_0[3];
};

class CIconFinder {
public:
    unsigned findRects(const CIconKey &key, const CGMapRect *&rects) __asm__("FUN_08d1cfcc");
    int findRect(const CIconKey &key, const CGMapRect *&rect) __asm__("FUN_08d1d13c");
    int findLimitRect(const CIconKey &key, const CGMapRect *&rect) __asm__("FUN_08d1cf90");
    int findValues(const CIconKey &key, const int *&values, unsigned &amount) __asm__("FUN_08d1db96");
    int findFlag(const CIconKey &key, int &flag) __asm__("FUN_08d1dab4");
    int findArrow(const CIconKey &key, const CGMapArrowStyle *&arrow) __asm__("FUN_08d1c540");
    int findLine(const CIconKey &key, const CGMapSignLine *&line) __asm__("FUN_08d1c580");
    unsigned findParts(const CIconKey &key, const CGMapSignPart *&parts) __asm__("FUN_08d1c650");
    int findFont(const CIconKey &key, CGMapFontEntry &font) __asm__("FUN_08d1d238");

private:
    int m_0[2];
};

class CGMapFonts {
public:
    void append(CGMapFont *const &font) { insert(m_count, 1, &font); }

private:
    void insert(int index, int amount, CGMapFont *const *fonts) __asm__("FUN_08d04a60");

    int m_count;
    int m_4[3];
};

class CGMapRGSStyleDB {
public:
    void load() __asm__("FUN_08d5596c");

private:
    enum { StylePart = 4, MaximumFonts = 50, BarImageAmount = 3 };
    enum Bargraph { BarStacked = 1, BarSteps = 2, BarStackedInverted = 3 };

    void *m_vtable;
    void *m_provider;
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
    CGMapFonts m_fonts;
    int m_isCommaPreferred;
    unsigned char m_bargraph;
    CGMapRect m_signArea;
    CGMapRectPoint m_barPosition;
    CGMapRectPoint m_barOffset;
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

void CGMapRGSStyleDB::load()
{
    m_currentLine = 0;
    m_currentParts = 0;
    m_currentPartAmount = 0;
    m_turnToLines = 0;
    m_turnToLineAmount = 0;
    m_turnToParts = 0;
    m_turnToPartAmount = 0;
    m_turnToStreetRect = 0;
    m_currentStreetRect = 0;
    m_restTime = 0;
    m_distanceRects[0] = 0;
    m_distanceRects[1] = 0;
    m_restDistance = 0;
    m_airDistance = 0;
    m_speedLimit = 0;
    m_overlapBitmaps = 0;
    m_configurations = 0;
    m_configurationAmount = 0;
    m_transparentRects = 0;
    m_isCommaPreferred = 0;

    m_key.set(s_transparencyRectsOld, StylePart);
    m_transparentRectAmount = m_finder.findRects(m_key, m_transparentRects);
    if (!m_transparentRects) {
        m_key.set(s_transparentRects, StylePart);
        m_transparentRectAmount = m_finder.findRects(m_key, m_transparentRects);
    }
    m_key.set(s_distance, StylePart);
    m_finder.findRect(m_key, m_distance);
    m_key.set(s_currentStreet, StylePart);
    m_finder.findRect(m_key, m_currentStreet);
    m_key.set(s_direction, StylePart);
    m_finder.findRect(m_key, m_direction);
    m_directionIndexAmount = 0;
    m_key.set(s_directionIndices, StylePart);
    m_finder.findValues(m_key, m_directionIndices, m_directionIndexAmount);
    m_key.set(s_preferDotOrComma, StylePart);
    m_finder.findFlag(m_key, m_isCommaPreferred);
    m_key.set(s_restTime, StylePart);
    m_finder.findRect(m_key, m_restTime);
    m_key.set(s_restDistance, StylePart);
    m_finder.findRect(m_key, m_restDistance);
    m_key.set(s_airDistance, StylePart);
    m_finder.findRect(m_key, m_airDistance);
    m_key.set(s_speedLimitRect, StylePart);
    m_finder.findLimitRect(m_key, m_speedLimit);
    m_key.set(s_directionArrow, StylePart);
    m_finder.findArrow(m_key, m_directionArrow);
    m_key.set(s_turnToStreet, StylePart);
    m_finder.findRect(m_key, m_turnToStreetRect);
    m_key.set(s_currentStreet, StylePart);
    m_finder.findRect(m_key, m_currentStreetRect);
    m_key.set(s_currentStreetBlock, StylePart);
    m_finder.findLine(m_key, m_currentLine);
    m_key.set(s_currentStreetParts, StylePart);
    unsigned partAmount = m_finder.findParts(m_key, m_currentParts);
    if (partAmount)
        m_currentPartAmount = partAmount;

    m_key.set(s_overlapBitmap, StylePart);
    const int *values = 0;
    unsigned amount = 0;
    if (m_finder.findValues(m_key, values, amount) && values) {
        m_overlapBitmaps = (const CGMapOverlapBitmap *)values;
        m_overlapBitmapAmount = amount * sizeof(int) / sizeof(CGMapOverlapBitmap);
    }
    values = 0;
    amount = 0;
    m_key.set(s_smallManeuver, StylePart);
    if (m_finder.findValues(m_key, values, amount) && values) {
        m_smallHeader = values;
        values += 2;
        amount -= 2;
        m_smallBitmaps = (const CGMapManeuverBitmap *)values;
        m_smallBitmapAmount = amount * sizeof(int) / sizeof(CGMapManeuverBitmap);
    }
    values = 0;
    amount = 0;
    m_key.set(s_turnToStreetBlock, StylePart);
    if (m_finder.findValues(m_key, values, amount) && values) {
        m_turnToLines = (const CGMapSignLine *)values;
        m_turnToLineAmount = amount * sizeof(int) / sizeof(CGMapSignLine);
    }
    m_key.set(s_distanceRect0, StylePart);
    m_finder.findRect(m_key, m_distanceRects[0]);
    m_key.set(s_distanceRect1, StylePart);
    m_finder.findRect(m_key, m_distanceRects[1]);
    m_key.set(s_turnToStreetParts, StylePart);
    partAmount = m_finder.findParts(m_key, m_turnToParts);
    if (partAmount)
        m_turnToPartAmount = partAmount;

    for (unsigned i = 0; i < MaximumFonts; i++) {
        char name[12];
        sprintf(name, s_font, i);
        m_key.set(name, StylePart);
        CGMapFontEntry entry;
        if (!m_finder.findFont(m_key, entry))
            break;
        m_fonts.append(loadFont(entry.m_data, entry.m_size, entry.m_style, entry.m_spacing));
    }

    const int *bar = 0;
    amount = 0;
    m_key.set(s_bargraph, StylePart);
    if (m_finder.findValues(m_key, bar, amount) && bar) {
        m_bargraph = bar[0];
        m_key.set(s_barBitmaps, StylePart);
        m_finder.findValues(m_key, m_barImages, m_barImageAmount);
        const int isStacked = m_bargraph == BarStacked || m_bargraph == BarStackedInverted;
        if (isStacked) {
            if (m_barImageAmount != BarImageAmount)
                hbAssertFailed(288, s_file);
            m_barPosition = CGMapRectPoint(bar[1], bar[2]);
            m_barOffset = CGMapRectPoint(bar[3], bar[4]);
        }
        if (m_bargraph == BarSteps) {
            m_barBackground = bar[1];
            m_barBackgroundPosition = CGMapRectPoint(bar[2], bar[3]);
            m_barPosition = CGMapRectPoint(bar[4], bar[5]);
        }
    }

    m_configurations = 0;
    m_configurationAmount = 0;
    m_key.set(s_configurationChange, StylePart);
    values = 0;
    amount = 0;
    if (m_finder.findValues(m_key, values, amount) && values) {
        m_configurations = (const CGMapStyleConfiguration *)values;
        m_configurationAmount = amount * sizeof(int) / sizeof(CGMapStyleConfiguration);
    }
}
