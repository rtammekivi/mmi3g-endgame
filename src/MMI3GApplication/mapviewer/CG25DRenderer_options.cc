/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const char textBufferTexSize[] __asm__("s_09a0c5e8");
extern const char textNumOfBufferTextures[] __asm__("s_09a0c5fc");
extern const char textBufferSurfaceSize[] __asm__("s_09a0c618");
extern const char textBufferTileMapWidth[] __asm__("s_09a0c630");

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");
void setBufferOption(void *renderer, const CHBString &name) __asm__("FUN_0930d444");

static inline const char *data(const CHBString &string)
{
    return *reinterpret_cast<const char *const *>(&string);
}

static inline int isEqual(const CHBString &a, const CHBString &b)
{
    int isEqual = 0;
    if (a.length() == b.length()) {
        isEqual = 1;
        if (data(a) != data(b))
            isEqual = compareTextIgnoreCase(a.c_str(), b.c_str()) == 0;
    }
    return isEqual;
}

void setBufferOption(void *, const CHBString &name)
{
    if (isEqual(name, textBufferTexSize)) {
    } else if (isEqual(name, textNumOfBufferTextures)) {
    } else if (isEqual(name, textBufferSurfaceSize)) {
    } else if (isEqual(name, textBufferTileMapWidth)) {
    }
}
