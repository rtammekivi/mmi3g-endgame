#ifndef CGGRJOBCONTEXT_H
#define CGGRJOBCONTEXT_H

#pragma interface

#include "CGGRDrawContext.h"

extern "C" void *memset(void *data, int value, unsigned size);

class CGMapRenderTarget {
public:
    CGMapRenderTarget();
    int width() const { return m_width; }
    int height() const { return m_height; }

private:
    int m_width;
    int m_height;
    int m_8[36];
};

struct SGGRJobTransform {
    SGGRJobTransform() { memset(m_values, 0, sizeof(m_values)); }
    SGGRJobTransform(const SGGRJobTransform &other)
    {
        memset(m_values, 0, sizeof(m_values));
        *this = other;
    }
    SGGRJobTransform &operator=(const SGGRJobTransform &other)
    {
        m_values[0][0] = other.m_values[0][0];
        m_values[0][1] = other.m_values[0][1];
        m_values[0][2] = other.m_values[0][2];
        m_values[1][0] = other.m_values[1][0];
        m_values[1][1] = other.m_values[1][1];
        m_values[1][2] = other.m_values[1][2];
        return *this;
    }

    double m_values[2][3];
};

struct SGGRJobTarget {
    int m_0[5];
    SGGRJobTransform m_view;
    SGGRJobTransform m_screen;
    int m_116[12];
    int m_164[2];

    const SGGRJobTransform *view() const { return &m_view; }
    const SGGRJobTransform *screen() const { return &m_screen; }
};

class CGGRStopFlag {
public:
    CGGRStopFlag() { m_isStopped = 0; }
    int isStopped() const { return m_isStopped; }

private:
    int m_isStopped;
};

class CGGRColor {
public:
    CGGRColor();

private:
    unsigned m_value;
};

struct SGGRJobContext {
    SGGRJobContext(CGMapRenderTarget *target, const CGGRStopFlag *isStopped, const int *device, const SGGRJobTransform *transform, const SGGRJobTransform *view, const SGGRJobTransform *screen, float scale, int graphics, int flags, int kind, int level, int width, const SGGRJobTarget *owner, float longest, int features);
    ~SGGRJobContext() {}

    CGMapRenderTarget *m_target;
    const CGGRStopFlag *m_isStopped;
    const SGGRJobTransform *m_view;
    const SGGRJobTransform *m_screen;
    const SGGRJobTransform *m_projection;
    CGGRTransform m_transform;
    CGGRTransform m_screenTransform;
    const int *m_device;
    int m_isSmooth;
    int m_isBlended;
    unsigned char m_textureKind;
    signed char m_capWidth;
    CGGRValue m_scales[2];
    CGGRValue m_capScales[2];
    CGGRValue m_direction;
    float m_scale;
    int m_graphics;
    int m_flags;
    int m_isRounded;
    int m_kind;
    int m_scaledLevel;
    int m_176;
    int m_level;
    int m_width;
    int m_isPatterned;
    CGGRValue m_sides[4][2];
    const SGGRJobTarget *m_owner;
    CGGRValue m_halfWidths[2];
    int m_lineWidth;
    CGGRColor m_colors[2];
    CGGRTransform m_modelView;
    int m_isMitered;
    int m_changes;
    int m_pass;
    float m_longest;
    int m_features;
};

#endif
