/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZmlRK11CGMapVectorf=0x08d0f2c0 */
#include "CGMapVector.h"

float length(const CGMapVector &vector) __asm__("FUN_08d12bac");
CGMapVector operator*(const CGMapVector &vector, float factor);
void normalize(CGMapVector &vector) __asm__("FUN_09275e40");

void normalize(CGMapVector &vector)
{
    float size = length(vector);
    if (size > 0.0f)
        vector = vector * (1.0f / size);
}
