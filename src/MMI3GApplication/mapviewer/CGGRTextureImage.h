#ifndef CGGRTEXTUREIMAGE_H
#define CGGRTEXTUREIMAGE_H

class CGGRTextureImage {
public:
    CGGRTextureImage(int isSmooth, int isRepeated, int isModulated);
    ~CGGRTextureImage();
    void bind() __asm__("FUN_092cf10c");
    void load(int width, int height, const void *pixels, int internalFormat, int format, int type) __asm__("FUN_092cf16c");
    void load(int width, int height, int hasAlpha, const void *pixels) __asm__("FUN_092cf2a0");
    int width() const { return m_width; }
    int height() const { return m_height; }
    int hasAlpha() const { return m_hasAlpha; }

private:
    int m_texture;
    int m_width;
    int m_height;
    int m_isSmooth;
    int m_isRepeated;
    int m_isModulated;
    int m_hasAlpha;
    float m_aspect;
};

#endif
