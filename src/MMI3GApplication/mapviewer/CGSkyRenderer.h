#ifndef CGSKYRENDERER_H
#define CGSKYRENDERER_H

class CGSkySurface {
public:
    void setConfiguration(int configuration) __asm__("FUN_08d075c4");
    void resetConfiguration() __asm__("FUN_08d075d2");
};

class CGSkyImage {
public:
    int width() const __asm__("FUN_08d0f238");
    int height() const __asm__("FUN_08d0f248");
    void pixels(unsigned short *&pixels, void *&palette, int kind, int &isOwned) const __asm__("FUN_08d0f258");

    int m_0[4];
    int m_id;
};

class CGMapStyleSky;
class CGMapProjection;
class CGMapPosition;

class CGSkyRenderer {
public:
    void loadTexture(const CGSkyImage *image) __asm__("FUN_092ecfe0");
    void draw(CGMapStyleSky *sky, const CGMapProjection *projection, int mode, float heightScale, float bottom, const CGMapPosition &position,
        double depthScale, float radius, float angle) __asm__("FUN_092ed864");

private:
    void drawStrip(const float *colors, const float *vertices, int count) __asm__("FUN_092ecf40");
    void drawTexturedStrip(const float *textureCoords, const float *vertices, int count) __asm__("FUN_092ecf90");
    void releaseTexture() __asm__("FUN_092ed184");

    unsigned m_texture;
    int m_imageId;
    int m_configuration;
    CGSkySurface *m_surface;
};

#endif
