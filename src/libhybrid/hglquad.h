#ifndef HGLQUAD_H
#define HGLQUAD_H

typedef struct HGLTexture HGLTexture;

typedef struct HGLQuad {
    HGLTexture *texture;
    int sx;
    int sy;
    int sw;
    int sh;
    float x;
    float y;
    float w;
    float h;
} HGLQuad;

#endif
