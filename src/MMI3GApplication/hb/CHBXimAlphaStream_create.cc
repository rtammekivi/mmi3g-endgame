/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN17CHBXimAlphaStreamC1EPKhP14CHBAlphaStream=0x0924385c _ZN23CHBXimNibbleAlphaStreamC1EPKhP14CHBAlphaStream=0x09243be0 */
#include "CHBXimBitmapImplementation.h"

enum { AlphaPackedBytes = 9, AlphaPackedNibbles = 12 };

CHBAlphaStream *createByteAlphaStream(const CHBXimBitmapImplementation &bitmap, CHBAlphaStream *mask)
    __asm__("FUN_092438fc");
CHBAlphaStream *createNibbleAlphaStream(const CHBXimBitmapImplementation &bitmap, CHBAlphaStream *mask)
    __asm__("FUN_09243c80");

CHBAlphaStream *createByteAlphaStream(const CHBXimBitmapImplementation &bitmap, CHBAlphaStream *mask)
{
    CHBAlphaStream *stream = 0;
    if (bitmap.alphaStreamType() == AlphaPackedBytes) {
        const unsigned char *data = bitmap.alphaData();
        if (data)
            stream = new CHBXimAlphaStream(data, mask);
    }
    return stream;
}

CHBAlphaStream *createNibbleAlphaStream(const CHBXimBitmapImplementation &bitmap, CHBAlphaStream *mask)
{
    CHBAlphaStream *stream = 0;
    if (bitmap.alphaStreamType() == AlphaPackedNibbles) {
        const unsigned char *data = bitmap.alphaData();
        if (data)
            stream = new CHBXimNibbleAlphaStream(data, mask);
    }
    return stream;
}
