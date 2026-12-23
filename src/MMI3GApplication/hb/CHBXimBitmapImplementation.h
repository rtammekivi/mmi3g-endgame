#ifndef CHBXIMBITMAPIMPLEMENTATION_H
#define CHBXIMBITMAPIMPLEMENTATION_H

#pragma interface
#include "CHBXimStreams.h"

class CHBBitmapSize {
public:
    CHBBitmapSize() : m_width(0), m_height(0) {}
    CHBBitmapSize(int width, int height) : m_width(width), m_height(height) {}
    CHBBitmapSize &operator=(const CHBBitmapSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }

    int m_width;
    int m_height;
};

class CHBBitmapImplementation {
public:
    CHBBitmapImplementation();
    CHBBitmapImplementation(const CHBBitmapImplementation &other);
    virtual ~CHBBitmapImplementation();
    virtual void vf08();
    virtual CHBColorStream *createColorStream() = 0;
    virtual CHBAlphaStream *createAlphaStream() = 0;
    virtual CHBBitmapImplementation *clone() const = 0;
    const CHBBitmapSize &size() const { return m_size; }

protected:
    void setFormat(int format, unsigned depth) __asm__("FUN_08c8396c");
    void setAlpha(int levels, int transparent, int opaque) __asm__("FUN_08c83986");

    int m_4;
    int m_8;
    CHBBitmapSize m_size;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
};

struct CHBXimHeader {
    int m_id;
    unsigned short m_width;
    unsigned short m_height;
    unsigned char m_kind;
    unsigned char m_depth;
    unsigned char m_flags;
    unsigned char m_compression;
    const int *m_color;
    unsigned char m_alphaDepth;
    unsigned char m_alphaCompression;
    const int *m_alpha;
    unsigned char m_maskCompression;
    const int *m_mask;
    const unsigned *m_additionalData;
};

class CHBXimBitmapImplementation : public CHBBitmapImplementation {
public:
    CHBXimBitmapImplementation(const CHBXimHeader &header);
    CHBXimBitmapImplementation(const CHBXimBitmapImplementation &other);
    virtual ~CHBXimBitmapImplementation();
    virtual CHBColorStream *createColorStream() __asm__("FUN_09243438");
    virtual CHBAlphaStream *createAlphaStream() __asm__("FUN_09243340");
    virtual CHBBitmapImplementation *clone() const;
    virtual void processAdditionalData(unsigned id, unsigned size, const unsigned *data);

    static CHBXimBitmapImplementation *create(const void *data) __asm__("FUN_09243044");
    int colorStreamType() const __asm__("FUN_09242e28");
    const unsigned char *alphaData() const { return reinterpret_cast<const unsigned char *>(m_alpha); }
    int alphaStreamType() const __asm__("FUN_09242ea0");

private:
    int pixelFormat() const __asm__("FUN_09242d00");
    void setSize(int width, int height) __asm__("FUN_09242d7c");
    void scanAdditionalData() __asm__("FUN_09242efc");
    CHBAlphaStream *createMaskStream() __asm__("FUN_09243290");

    unsigned short m_id;
    unsigned char m_kind;
    unsigned char m_depth;
    unsigned char m_flags;
    unsigned char m_compression;
    const int *m_color;
    unsigned char m_alphaDepth;
    unsigned char m_alphaCompression;
    const int *m_alpha;
    unsigned char m_maskCompression;
    const int *m_mask;
    const unsigned *m_additionalData;
};

#endif
