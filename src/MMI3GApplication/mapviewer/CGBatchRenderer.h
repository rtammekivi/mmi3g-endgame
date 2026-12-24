#ifndef CGBATCHRENDERER_H
#define CGBATCHRENDERER_H

#include "CGGRImage.h"

struct CGTextureCoordinates {
    float m_left;
    float m_right;
    float m_bottom;
    float m_top;
    unsigned m_texture;
};

struct CGVertex {
    CGVertex() {}

    CGVector m_position;
    float m_horizontal;
    float m_vertical;
    unsigned m_color;
};

typedef CHBList<CGVertex> CGVertexList;

class CGBatchRenderer : public CGVertexList {
public:
    void start();
    void stop();
    void cancel() __asm__("FUN_08d10e94");
    void flush(int isSmooth);
    void add(const CGVector *corners, const CGTextureCoordinates &coordinates, unsigned color, int isSmooth);

private:
    unsigned m_texture;
    int m_isStarted;
    int m_isSmooth;
};

extern CGBatchRenderer batchRenderer __asm__("d_09d0cae4");

#endif
