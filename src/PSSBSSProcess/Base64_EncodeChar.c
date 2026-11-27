/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
char Base64_EncodeChar(unsigned char c) __asm__("FUN_08104f7c");

char Base64_EncodeChar(unsigned char c)
{
    if (c <= 25)
        return (c + 'A') & 0x7f;
    if (c <= 51)
        return (c + 'a' - 26) & 0x7f;
    if (c <= 61)
        return (c + '0' - 52) & 0x7f;
    if (c == 62)
        return '+';
    if (c == 63)
        return '/';
    return 0;
}
