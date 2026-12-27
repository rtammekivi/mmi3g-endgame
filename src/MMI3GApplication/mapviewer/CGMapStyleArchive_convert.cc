/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CGMapStyleArchive7convertER15CGMapStyleImageiiPPhS3_Pi=0x08d1ef8c _Z10copyPixelsRK15CGMapStyleImageiPPhS3_=0x08d1ee90 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_CAPACITY_CTOR
#include "CGMapStyleArchive.h"
#include "CGMapStyleImagePixels.h"

extern const char s_09831e7c[] __asm__("s_09831e7c");
extern const char s_09831ecc[] __asm__("s_09831ecc");
int glFormat(int format) __asm__("FUN_092586a0");
void allocateAlphas(int target, int size, unsigned char **pixels, unsigned char **alpha) __asm__("FUN_092586bc");
void allocatePixels(int format, int size, unsigned char **pixels, unsigned char **alpha) __asm__("FUN_0925925c");
void convertPixels(int target, int source, int width, int height, unsigned char **pixels, unsigned char **alpha,
                   int *isAllocated, int padding) __asm__("FUN_0925871c");
void hbAssertMessage(int line, const char *file, const char *message) __asm__("FUN_0807eea8");

void CGMapStyleArchive::convert(CGMapStyleImage &image, int format, int target, unsigned char **pixels,
                                unsigned char **alpha, int *const isAllocated)
{
    int isAlphaTarget = target == 7;
    int isAlphaSource = format == 16;
    int padding = 0;
    if ((isAlphaTarget | isAlphaSource) == 1) {
        if (!*alpha) {
            allocateAlphas(7, image.width() * image.height(), pixels, alpha);
            *isAllocated = 1;
        }
        copyFirstAlphas(image, alpha);
        if (isAlphaSource > 0) {
            int source = glFormat(16);
            convertPixels(target, source, image.width(), image.height(), pixels, alpha, isAllocated, 0);
        }
    } else if (!(isAlphaSource > 0)) {
        if (!*pixels && !*alpha) {
            allocatePixels(format, image.width() * image.height(), pixels, alpha);
            *isAllocated = 1;
        }
        copyPixels(image, format, pixels, alpha);
        int source = glFormat(format);
        convertPixels(target, source, image.width(), image.height(), pixels, alpha, isAllocated, padding);
    } else {
        CHBString message(256);
        message.format(s_09831ecc);
        hbAssertMessage(365, s_09831e7c, message.c_str());
        *pixels = 0;
        *alpha = 0;
        *isAllocated = 0;
    }
}
