/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: */
#include "CHBCrc.h"

extern const unsigned crcTables[][256] __asm__("d_09a5901c");
extern const unsigned short crcWidths[] __asm__("d_09a5a01c");
extern const int crcReflected[] __asm__("d_09a5a034");
extern const unsigned crcFinalXors[] __asm__("d_09a5a044");

void CHBCrc::update(unsigned char value)
{
    int type = m_type;
    const unsigned &finalXor = crcFinalXors[type];
    unsigned crc = m_value ^ finalXor;
    unsigned char index;
    if (crcReflected[type]) {
        index = crc;
        crc >>= 8;
    } else {
        index = crc >> (crcWidths[type] - 8);
        crc <<= 8;
    }
    index ^= value;
    crc ^= crcTables[type][index];
    m_value = crc ^ crcFinalXors[type];
    const unsigned short &width = crcWidths[type];
    m_value &= 0xffffffff >> (32 - width);
}
