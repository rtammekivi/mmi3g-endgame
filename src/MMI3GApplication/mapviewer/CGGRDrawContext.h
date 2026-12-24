#ifndef CGGRDRAWCONTEXT_H
#define CGGRDRAWCONTEXT_H

#pragma interface

#include "CGGRTransform.h"

class CGGRDisplayList;
class CGMapRenderTarget;
class CGColor;
class CGGRLineRenderer;

class CGGRMutex {
public:
    void lock() __asm__("FUN_08d0f5f0");
    void unlock() __asm__("FUN_08d0f6b0");
};

class CGGRValue {
public:
    CGGRValue() : m_value(0) {}
    CGGRValue(int value) : m_value(value) {}
    CGGRValue(float value) : m_value(value) {}
    CGGRValue(const CGGRValue &other) : m_value(other.m_value) {}
    ~CGGRValue() {}
    CGGRValue &operator=(const CGGRValue &other)
    {
        m_value = other.m_value;
        return *this;
    }
    void negate() { m_value = -m_value; }
    CGGRValue &operator+=(const CGGRValue &other)
    {
        m_value += other.m_value;
        return *this;
    }
    CGGRValue &operator-=(const CGGRValue &other)
    {
        m_value -= other.m_value;
        return *this;
    }
    CGGRValue &operator*=(const CGGRValue &other)
    {
        m_value *= other.m_value;
        return *this;
    }
    const float &value() const { return m_value; }

private:
    float m_value;
};

inline CGGRValue operator+(const CGGRValue &a, const CGGRValue &b)
{
    return CGGRValue(a.value() + b.value());
}

inline CGGRValue operator*(const CGGRValue &a, const CGGRValue &b)
{
    return CGGRValue(a.value() * b.value());
}


struct SGGRTextureCoord {
    float m_s;
    float m_t;
};

struct SGGRDevice {
    int m_0[2];
    CGGRMutex m_mutex;
};

class CGGRDirection {
public:
    CGGRDirection(int value) : m_value(value) {}
    ~CGGRDirection() {}
    float value() const { return m_value; }

private:
    float m_value;
};

class CGGRGraphics {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void begin(CGMapRenderTarget *target);
    virtual void unused3();
    virtual void setColor(const CGColor &color);
    virtual void disable(unsigned capability);
    virtual void disableClient(unsigned array);
    virtual void draw(int mode, int first, int count);
    virtual void drawElements(int mode, int count, int type, const void *indices);
    virtual void enable(unsigned capability);
    virtual void enableClient(unsigned array);
    virtual void unused11();
    virtual void unused12();
    virtual void loadIdentity();
    virtual void unused14();
    virtual void unused15();
    virtual void setMatrixMode(int mode);
    virtual void loadMatrix(const CGGRTransform &transform);
    virtual void unused18();
    virtual void multMatrix(const float *matrix);
    virtual void popMatrix();
    virtual void pushMatrix();
    virtual void scale(float x, float y, float z);
    virtual void setTexturePointer(int components, int type, int stride, const void *pointer);
    virtual void translate(float x, float y, float z);
    virtual void setVertexPointer(int components, int type, int stride, const void *pointer);
    virtual void unused26();
    virtual int hasShortVertices();
    virtual void setClipping(int isClipped);
    virtual void unused29();
    virtual void unused30();
    virtual void unused31();
    virtual void unused32();
    virtual void setBlendColors(int width, const unsigned &color, const unsigned &borderColor);
    virtual void bindBuffer(int buffer);
    virtual void nextRanges(int &firstVertex, int &vertexCount, int &firstIndex, int &indexCount, int size);
    virtual int endList();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual void unused40();
    virtual void setAlpha(float alpha);
    virtual void beginList(CGGRDisplayList *list);
    virtual void setRepeated(int isRepeated);
    int hasAlpha() const { return m_flags & 1; }
    void setLevel(int level)
    {
        m_4[0] = level;
        m_4[1] = -level;
    }
    int hasStipples() const
    {
        int flag = m_flags & 16;
        return flag != 0;
    }

    int m_4[2];
    int m_flags;
    int m_hasJoints;
};

struct SGGRDrawContext {
    void updateCapScale() __asm__("FUN_092efd94");
    CGGRGraphics *graphics() const { return m_graphics; }
    float lineScale() const
    {
        return sqrt(m_transform.m_values[0][0] * m_transform.m_values[0][0] + m_transform.m_values[1][0] * m_transform.m_values[1][0]);
    }
    float viewScale() const { return m_modelView.lineScale(); }
    int isSimplified() const { return (m_flags >> 5) & 1; }
    int isThin() const { return (m_flags >> 1) & 1; }
    int isFast() const { return m_features & 1; }
    int isCollected() const { return (m_features >> 2) & 1; }
    int hasStartCap() const { return !((m_flags >> 3) & 1); }
    int hasEndCap() const { return !((m_flags >> 4) & 1); }
    int hasCaps() const { return !(m_isRounded & 1); }
    int isTranslucent() const { return ((unsigned)m_176[1] >> 2) & 1; }
    int hasOutlines() const { return ((unsigned)m_176[1] >> 1) & 1; }
    int isAntialiased() const { return m_176[1] & 1; }
    int isDrawn() const { return !((m_features >> 2) & 1); }

    SGGRDevice *m_device;
    const int *m_isStopped;
    const CGGRTransform *m_view;
    const CGGRTransform *m_screen;
    int m_16;
    CGGRTransform m_transform;
    CGGRTransform m_screenTransform;
    CGGRLineRenderer *m_lineRenderer;
    int m_isSmooth;
    int m_isBlended;
    unsigned char m_textureKind;
    signed char m_capWidth;
    CGGRScale m_scaleX;
    CGGRScale m_scaleY;
    CGGRValue m_capScaleX;
    CGGRValue m_capScaleY;
    CGGRValue m_direction;
    float m_scale;
    CGGRGraphics *m_graphics;
    unsigned m_flags;
    int m_isRounded;
    int m_level;
    int m_scaledLevel;
    int m_176[3];
    int m_isPatterned;
    SGGRTextureCoord m_sides[2];
    SGGRTextureCoord m_capStart;
    SGGRTextureCoord m_capEnd;
    int m_224;
    CGGRValue m_halfWidthX;
    CGGRValue m_halfWidthY;
    int m_width;
    unsigned m_color;
    unsigned m_borderColor;
    CGGRTransform m_modelView;
    int m_isMitered;
    unsigned short *m_indices;
    int m_pass;
    CGGRValue m_longest;
    unsigned m_features;
};

#endif
