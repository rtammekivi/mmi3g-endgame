/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
typedef unsigned char UInt8;
typedef unsigned short UInt16;

void convertPixels(int targetFormat, int format, int width, int height, UInt16 **words, UInt8 **pixels, int *isGray, int flags) __asm__("FUN_0925871c");

class CGLetterSource {
public:
    void convert(int block, int width, int height, int targetFormat, UInt16 **words, UInt8 **pixels, int *isGray) const
        __asm__("FUN_0931f5c4");

private:
    enum { GrayPixels = 7 };

    int m_0;
    void *m_pixels;
    int m_8;
    int m_format;
};

void CGLetterSource::convert(int, int width, int height, int targetFormat, UInt16 **words, UInt8 **pixels, int *isGray) const
{
    *isGray = 0;
    if (m_format == GrayPixels) {
        *pixels = (UInt8 *)m_pixels;
        *words = 0;
    } else {
        *words = (UInt16 *)m_pixels;
        *pixels = 0;
    }
    convertPixels(targetFormat, m_format, width, height, words, pixels, isGray, 0);
}
