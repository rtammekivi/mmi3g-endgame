/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

#include "xacTrace.h"

extern const char s_bitsV5[] __asm__("s_0943708c");
extern const char s_bitsV6[] __asm__("s_094370d4");
extern const char s_bitsOld[] __asm__("s_0943711c");
extern const char s_tooManyElements[] __asm__("s_09437164");

typedef struct {
    short m_version;
    char m_reserved2[42];
    unsigned char m_nameBits;
    unsigned char m_nameElementBits;
    unsigned char m_vectorBits;
    unsigned char m_vectorElementBits;
    unsigned char m_poiBits;
    unsigned char m_poiElementBits;
    unsigned char m_areaBits;
    char m_reserved51[3];
    short m_elements;
    int m_reserved56;
    int m_counts[6];
    int m_largeCounts[4];
} SXacBounds;

int xacCheckBits(const SXacBounds *bounds) __asm__("FUN_0828078c");

int xacCheckBits(const SXacBounds *bounds)
{
    if (bounds->m_nameBits != 32 || bounds->m_nameElementBits != 12 || bounds->m_vectorBits != 16 ||
        bounds->m_vectorElementBits != 12 || bounds->m_poiBits != 16 || bounds->m_poiElementBits != 10 ||
        bounds->m_areaBits != 18) {
        if (bounds->m_version == 5) {
            if (bounds->m_nameBits <= 32 && bounds->m_vectorBits <= 16 && bounds->m_areaBits <= 18) {
                xacTrace(s_bitsV5, bounds->m_nameElementBits, 12);
            } else {
                xacTrace(s_bitsV5, bounds->m_nameElementBits, 12);
                return -1;
            }
        } else if (bounds->m_version > 5) {
            if (bounds->m_counts[0] > 0xfffe || bounds->m_counts[1] > 0xfffe || bounds->m_counts[2] > 0xfffe ||
                bounds->m_counts[3] > 0xfffe || bounds->m_counts[4] > 0xfffe || bounds->m_counts[5] > 0xfffe ||
                bounds->m_largeCounts[0] > 0x3fffe || bounds->m_largeCounts[1] > 0x3fffe ||
                bounds->m_largeCounts[2] > 0x3fffe || bounds->m_largeCounts[3] > 0x3fffe) {
                xacTrace(s_bitsV6, bounds->m_nameElementBits, 12);
                return -1;
            }
            xacTrace(s_bitsV6, bounds->m_nameElementBits, 12);
        } else {
            xacTrace(s_bitsOld, bounds->m_version, bounds->m_nameElementBits, 12);
            return -1;
        }
    }
    if (bounds->m_elements > 4092) {
        xacTrace(s_tooManyElements, bounds->m_elements, 4092);
        return -1;
    }
    return 0;
}
