#include <unistd.h>
extern const unsigned short crcTable[256] __asm__("d_08097f64");
unsigned short crc16(unsigned short crc, const unsigned char *p, int n) __asm__("FUN_08089fdc");
unsigned short crc16(unsigned short crc, const unsigned char *p, int n)
{
    while (n--)
        crc = (crc << 8) ^ crcTable[(crc >> 8) ^ *p++];
    return crc;
}
extern int consoleFd __asm__("d_0809a918");
extern int consoleChar __asm__("d_080997e8");
int consoleSetLevel(int c) __asm__("FUN_0806d904");
int consoleRead() __asm__("FUN_08089d5c");
int consoleRead()
{
    char c;
    int r;
    if (consoleFd != -1) {
        if (__builtin_expect(read(consoleFd, &c, 1) == 1, 1)) {
            consoleChar = c;
            consoleSetLevel(c);
            r = c;
        } else
            r = -1;
    } else
        r = -1;
    return r;
}
