extern unsigned int crc32_update(unsigned int crc, const unsigned char *buf, unsigned int len) __asm__("FUN_00011d6c");

unsigned int crc32_buf(const unsigned char *buf, unsigned int len) __asm__("FUN_00011e0c");

unsigned int crc32_buf(const unsigned char *buf, unsigned int len)
{
    return crc32_update(0, buf, len);
}
