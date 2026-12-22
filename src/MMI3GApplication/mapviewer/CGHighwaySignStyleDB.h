#ifndef CGHIGHWAYSIGNSTYLEDB_H
#define CGHIGHWAYSIGNSTYLEDB_H

#include "CGMapStyleProperties.h"
#include "CGSceneryTileLists.h"
#include "CHBList.h"

#pragma interface

class CHBString;
class CGImage;
class CGPRFont;

struct CGMapStyleArchiveView {
    int m_0;
    CGMapStyleProperties m_properties;
    CGMapStylePath m_path;
};

const CGImage *loadStyleImage(const CGMapStylePath *path, const char *name, void *context,
                              const CGMapStyleProperties *properties) __asm__("FUN_08d2012c");

struct CGHighwaySign {
    const char *m_imageName;
    int m_layout[4];
    int m_textWidth;
    int m_height;
    unsigned m_font;
    int m_colors[2];
};

struct CGHighwayBigSign {
    unsigned m_firstType;
    unsigned m_lastType;
    CGHighwaySign m_sign;
};

struct CGHighwayExitSign {
    unsigned m_firstType;
    unsigned m_lastType;
    CGHighwaySign m_right;
    CGHighwaySign m_left;
};

class CGHighwaySignStyleDB {
public:
    enum Side { RightSide = 1 };

    const CGHighwaySign *exitSign(unsigned type, int side, const CGImage **image, void *context) const;
    int isIgnored(int type) const;
    const CGHighwayBigSign *bigSign(unsigned type, const CGImage **image, void *context) const;
    const CGHighwaySign *smallSign(int type, const CHBString &text, const CHBString &shortText,
                                   const CGImage **image, void *context, unsigned *options);
    int setNight(int flags, int mask) __asm__("FUN_08d04e3c");

private:
    int fittingSign(const CHBString &text, const CGHighwaySign *signs, unsigned count) const;
    void load() __asm__("FUN_08d04b60");

    CGMapStyleArchiveView *m_archive;
    CGMapStyleProperties m_properties;
    CGMapStylePath m_path;
    const CGHighwayBigSign *m_bigSigns;
    unsigned m_bigSignCount;
    const CGHighwayExitSign *m_exitSigns;
    unsigned m_exitSignCount;
    const CGHighwayBigSign *m_streetSigns;
    unsigned m_streetSignCount;
    const unsigned *m_smallArrow;
    int m_verticalLine;
    CScreenRect m_signArea;
    int m_lineSpace;
    int m_arrowSpace;
    int m_highArrow;
    int m_arrowColumnSpace;
    int m_arrowSignSpace;
    int m_lineHeight;
    int m_exitSignBottom;
    int m_minimumWidth;
    int m_isDay;
    const int *m_ignoredTypes;
    CHBList<CGPRFont *> m_fonts;
};

#endif
