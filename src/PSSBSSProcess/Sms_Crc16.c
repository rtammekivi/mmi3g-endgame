/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const unsigned int sms_crc16Table[256] __asm__("d_08350909+3");

unsigned int Sms_Crc16(const char *s) __asm__("FUN_0815aa48");

unsigned int Sms_Crc16(const char *s)
{
    unsigned int crc = 0xffff;

    if (s != 0) {
        while (*s != 0) {
            crc = sms_crc16Table[((crc >> 8) ^ *s) & 0xff] ^ ((crc << 8) & 0xffff);
            s++;
        }
    }
    return crc;
}
