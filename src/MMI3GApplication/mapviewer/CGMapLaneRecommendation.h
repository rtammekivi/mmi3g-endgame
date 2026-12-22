#ifndef CGMAPLANERECOMMENDATION_H
#define CGMAPLANERECOMMENDATION_H

#pragma interface

#include "CHBList.h"

struct CGLaneVertex {
    CGLaneVertex() : m_x(0), m_y(0), m_type(0) {}
    CGLaneVertex(int x, int y, int type) : m_x(x), m_y(y), m_type(type) {}
    CGLaneVertex(const CGLaneVertex &other) : m_x(other.m_x), m_y(other.m_y), m_type(other.m_type) {}
    ~CGLaneVertex() {}
    CGLaneVertex &operator=(const CGLaneVertex &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_type = other.m_type;
        return *this;
    }

    int m_x;
    int m_y;
    int m_type;
};

struct CGLanePreset {
    CGLanePreset(unsigned char type, unsigned char direction, unsigned char highlight, unsigned char shape);

    unsigned char m_type;
    unsigned char m_direction;
    unsigned char m_highlight;
    unsigned char m_shape;
};

struct CGLanePresetRow {
    CGLanePresetRow(const CGLanePreset *lanes, unsigned count);

    const CGLanePreset *m_lanes;
    unsigned m_count;
};

struct CGLaneData {
    CGLaneData();

    unsigned char m_type;
    char m_direction1;
    int m_multiDirection1;
    char m_direction2;
    int m_multiDirection2;
    char m_direction3;
    int m_multiDirection3;
    char m_direction4;
    int m_multiDirection4;
    int m_32[4];
    unsigned char m_highlight;
    unsigned char m_shape;
};

struct CGLaneImageSize {
    int isValid() const { return m_width && m_height; }

    int m_width;
    int m_height;
};

struct CGLaneImageSource {
    int m_0[2];
    CGLaneImageSize m_size;
};

class CGLaneImageSet {
public:
    int hasImages() const;

private:
    const CGLaneImageSource *m_day;
    const CGLaneImageSource *m_night;
};

class CGImage;
class CGMapStylePath;
class CGMapStyleProperties;

struct CGLanePoint {
    CGLanePoint(int x, int y) : m_x(x), m_y(y) {}
    CGLanePoint(const CGLanePoint &other) : m_x(other.m_x), m_y(other.m_y) {}

    int m_x;
    int m_y;
};

class CGLanePointers {
public:
    int count() const { return m_count; }

protected:
    void insert(int index, int count, void *const *items) __asm__("FUN_0805f480");
    void *const &at(int i) const __asm__("FUN_0807193c");

    int m_count;
    int m_capacity;
    void **m_items;
    void *m_default;
};

template <class T> class CGLanePointerList : public CGLanePointers {
public:
    void append(T *item) { insert(m_count, 1, (void *const *)&item); }
    T *operator[](int i) const { return (T *)at(i); }
};

class CGLanePath {
public:
    CGLanePath();
    const CHBList<CGLaneVertex> &vertices() const __asm__("FUN_08d5de48");
    CHBList<CGLaneVertex> &vertices() __asm__("FUN_08d5de70");
    int style() const { return m_style; }
    void setStyle(int style) { m_style = style; }

private:
    CHBList<CGLaneVertex> *m_vertices;
    int m_style;
};

struct CGLaneFigure {
    CGLaneFigure(unsigned short id);

    unsigned short m_id;
    CGLanePointerList<CGLanePath> m_paths;
};

struct CGLaneShape {
    CGLaneShape();
    ~CGLaneShape();

    CGLanePointerList<CGLaneFigure> m_figures;
    CGLanePointerList<CGLanePath> m_paths;
    CGLanePointerList<void> m_32;
};

struct CGLaneImageStyle {
    int m_0[2];
    int m_width;
    int m_height;
    int m_alignment;
};

struct CGLaneShapeStyle {
    int m_0[3];
    int m_horizon;
    int m_figures;
    int m_background;
    int m_backImage;
    int m_backX;
    int m_backY;
    int m_frontImage;
    int m_frontX;
    int m_frontY;
    int m_48[2];
};

struct CGLaneElement {
    unsigned m_minLanes;
    unsigned m_maxLanes;
    unsigned m_directions;
    unsigned m_highlights;
    unsigned m_shapes;
    unsigned m_shape;
    unsigned m_color;
    unsigned m_width;
    unsigned m_height;
    int m_x;
    int m_y;
};

struct CGLaneSpacing {
    unsigned m_minLanes;
    unsigned m_maxLanes;
    int m_vanishingX;
    int m_centre;
    unsigned m_distance;
    unsigned m_width;
};

class CGLaneRenderer {
public:
    virtual const CGImage *image(int id) = 0;
    virtual const CGLanePointerList<CGLaneFigure> *figures(int id) = 0;
    virtual void drawImage(const CGImage *image, int x, int y) = 0;
    virtual void drawShape(const CGLaneShape &shape, int id, unsigned color, int x, int y) = 0;
    virtual void clear(const CGLaneShapeStyle *style, int color) = 0;
};

class CGMapLaneRecommendation {
public:
    void loadStyles(CGMapStylePath &path, int part, const CGMapStyleProperties &properties);
    int setLanes(const CHBList<CGLaneData> &lanes);
    void draw(CGLaneRenderer *renderer) const;

private:
    enum {
        HighlightCount = 3,
        DirectionCount = 16,
        TypeCount = 6,
        ShapeCount = 8
    };

    const CGImage *laneImage(const CGLaneData &lane, CGLaneRenderer *renderer) const __asm__("FUN_08d05088");
    void project(CGLanePoint *point, const CGLaneSpacing &spacing) const __asm__("FUN_08d05160");
    void buildShape(CGLaneShape *shape, const CGLaneFigure &figure, const CGLaneSpacing &spacing,
                    const CGLaneElement &element, int x) const;
    void drawElement(CGLaneRenderer *renderer, const CGLanePointerList<CGLaneFigure> &figures,
                     const CGLaneElement &element, const CGLaneSpacing &spacing, int x) const;
    void drawShapes(CGLaneRenderer *renderer) const;

    const CGLaneImageStyle *m_imageStyle;
    const CGLaneShapeStyle *m_shapeStyle;
    unsigned m_version;
    CHBList<CGLaneData> m_lanes;
    int m_images[HighlightCount][DirectionCount][TypeCount];
    int m_shapeImages[HighlightCount][ShapeCount];
    int m_leftLineImage;
    int m_rightLineImage;
    const CGLaneElement *m_elements;
    unsigned m_elementCount;
    const CGLaneSpacing *m_spacings;
    unsigned m_spacingCount;
};

void appendPresetLanes(CHBList<CGLaneData> *lanes, int row);
unsigned directionMask(unsigned char direction);

#endif
