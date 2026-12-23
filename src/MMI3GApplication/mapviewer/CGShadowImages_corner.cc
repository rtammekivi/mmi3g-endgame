/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN13CGShadowCache11cornerImageEP14CGImageFactoryii=0x08d0e858 _ZN13CGShadowImageC1ERKtRKP7CGImage=0x08d0e2bc _ZN13CGShadowImageD1Ev=0x08d0e2d2 */
#include "CGShadowImages.h"

CGImage *CGShadowCache::cornerImage(CGImageFactory *factory, int radius, int opacity)
{
    unsigned short key = radius | opacity << 8;
    int index = indexOf(key);
    if (index < 0) {
        int diameter = radius * 2;
        int size = diameter + 24;
        int width = size + diameter;
        unsigned char *pixels = new unsigned char[width * width];
        for (int y = -radius; y < size + radius; y++) {
            int top = ATLEASTZERO(y - radius);
            int bottom = y + radius < size ? y + radius : size - 1;
            for (int x = -radius; x < size + radius; x++) {
                int left = ATLEASTZERO(x - radius);
                int right = x + radius < size ? x + radius : size - 1;
                unsigned char value = opacity * ATLEASTZERO(right - left + 1)
                                                            * ATLEASTZERO(bottom - top + 1)
                                                            / ((diameter + 1) * (diameter + 1));
                pixels[radius + x + (y + radius) * width] = value;
            }
        }
        CGImage *image = factory->createImage(width, width, AlphaImage, pixels);
        m_images.insertSorted(CGShadowImage(key, image));
        delete[] pixels;
        index = indexOf(key);
    }
    return m_images.at(index).m_image;
}
