#ifndef CGRENDERER_H
#define CGRENDERER_H

#pragma interface

#include "CGGRStyleStore.h"
#include "CGColor.h"

class CGImageFactory;
class CGAGLQnx;
class CGSurfaceQnx;

class CGRendererTexture {
public:
    CGRendererTexture(int texture);
    ~CGRendererTexture() {}

private:
    int m_0[3];
};

class CGRendererFace {
public:
    ~CGRendererFace();

private:
    int m_0;
};

class CGRendererTextures {
public:
    void release(CGRendererTexture *texture) __asm__("FUN_092b1a48");
};

struct SGRendererImage {
    int m_0[20];
};

struct SGRendererLabel {
    int m_0[9];
};

template <> CHBList<SGRendererImage>::CHBList();
template <> CHBList<SGRendererImage>::~CHBList();
template <> CHBList<SGRendererLabel>::CHBList();
template <> CHBList<SGRendererLabel>::~CHBList();

struct CGGRLightPlane {
    float m_x;
    float m_y;
};

struct CGGRLightPosition : CGGRLightPlane {
    float m_z;
};

class CGGRLight {
public:
    CGGRLight();
    ~CGGRLight();

private:
    int m_isEnabled;
    int m_4;
    float m_angle;
    int m_12;
    CGGRLightPosition m_position;
    float m_28;
    double m_scale;
};

class CGRendererPainter {
public:
    CGRendererPainter();
    virtual ~CGRendererPainter();

protected:
    int m_4[4];
    int m_20;
    int m_24[105];
};

class CGRenderer : public CGRendererPainter {
public:
    CGRenderer(CGImageFactory *factory, CGAGLQnx *graphics, void *images, int unknown, CGSurfaceQnx *device, void *painter,
               void *listener, const CHBList<int> *configurations, void *owner);
    virtual ~CGRenderer();

private:
    CGImageFactory *m_factory;
    CGAGLQnx *m_graphics;
    void *m_drawnImages;
    int m_456;
    CGSurfaceQnx *m_device;
    CGColor m_color;
    int m_priority;
    void *m_nameView;
    int m_476;
    CHBList<SGRendererImage> m_images;
    CGRendererTextures *m_textures;
    int m_576;
    int m_580;
    short m_584;
    int m_588;
    int m_592;
    int m_596;
    int m_600;
    int m_604;
    int m_608;
    int m_612;
    int m_616;
    int m_620;
    float m_ambient[3];
    float m_brightness;
    int m_640;
    CGRendererTexture m_texture;
    CGRendererFace *m_face;
    int m_660;
    CHBList<SGRendererLabel> m_labels;
    void *m_styles;
    CGGRLight m_light;
    void *m_painter;
    void *m_listener;
    CGGRStyleStore m_store;
    const CHBList<int> *m_configurations;
    void *m_owner;
    void *m_820;
};

#endif
