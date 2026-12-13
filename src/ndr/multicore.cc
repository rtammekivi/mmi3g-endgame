/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <unistd.h>
#include <string.h>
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
const char *aclineCommand(char *cmd) __asm__("FUN_080898c8");
extern int lineLen __asm__("d_0809a920");
extern char lineBuf[] __asm__("d_080a4120");
int consoleReadLine(int ch, char *buf, int n) __asm__("FUN_0806dc5c");
void consoleClose(int ch) __asm__("FUN_0806dd18");
void consoleInput(int fd) __asm__("FUN_08089da8");
void consoleInput(int fd)
{
    char ch = fd;
    int n = consoleReadLine(ch, lineBuf + lineLen, 254 - lineLen);
    if (n > 0) {
        char *line = lineBuf;
        int start = 0;
        for (int i = lineLen; i < lineLen + n; i++) {
            switch (lineBuf[i]) {
            case '\n':
                lineBuf[i] = 0;
                aclineCommand(line);
                line = lineBuf + i + 1;
                start = i + 1;
                break;
            case '\r':
            case 0:
                lineBuf[i] = ' ';
                break;
            }
        }
        lineLen += n;
        lineBuf[lineLen] = 0;
        if (start != 0) {
            int rem = lineLen - start;
            if (rem > 0) {
                memcpy(lineBuf, lineBuf + start, rem);
                lineLen = rem;
            } else
                lineLen = 0;
        }
    } else if (n < 0)
        consoleClose(ch);
}
unsigned mcNow() __asm__("FUN_0806f120");
int channelFd(char ch) __asm__("FUN_0806dbf0");
void mcLock() __asm__("FUN_0806dd60");
void mcUnlock() __asm__("FUN_0806e200");
extern int mcStop __asm__("d_0809a91c");
int waitInput(int *fd, unsigned until) __asm__("FUN_08089c1c");
int openConsole(unsigned until) __asm__("FUN_08089a24");
int multicoreFlush(int module, int ms) __asm__("FUN_08089eb4");
int multicoreFlush(int module, int ms)
{
    char ch = module;
    unsigned end = mcNow() + ms;
    int fd = channelFd(ch);
    if (mcStop != 0)
        return 0;
    mcLock();
    if (consoleFd < 0 && openConsole(end) < 0)
        return -1;
    int r;
    do {
        if (fd == -1)
            fd = channelFd(ch);
        r = waitInput(&fd, end);
        if (r == consoleFd)
            consoleRead();
        else if (r == fd)
            consoleInput(ch);
        else
            delay(100);
    } while (r != -1 && mcStop == 0 && mcNow() < end);
    mcUnlock();
    return consoleFd >= 0;
}
