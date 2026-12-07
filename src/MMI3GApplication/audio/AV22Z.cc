/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
struct L0907 {
    int m0;
    unsigned char *at(unsigned short i) __asm__("FUN_0835cd80");
};
unsigned short crc09079178(L0907 *l) __asm__("FUN_09079178");
unsigned short crc09079178(L0907 *l)
{
    unsigned short crc = 0xffff;
    unsigned short n = l->m0;
    for (unsigned short i = 0; i < n; i++) {
        unsigned short b = *l->at(i) << 8;
        for (unsigned short k = 0; k < 8; k++) {
            if ((crc ^ b) & 0x8000)
                crc = (crc << 1) ^ 0x1021;
            else
                crc <<= 1;
            b <<= 1;
        }
    }
    return crc;
}
