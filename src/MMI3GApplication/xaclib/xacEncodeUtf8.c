/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

int xacEncodeUtf8(const char *character, char *string, int size, int *used) __asm__("FUN_082864f2");

int xacEncodeUtf8(const char *character, char *string, int size, int *used)
{
    unsigned high;
    unsigned char low;

    if (!character || !string || !used)
        return -1;
    high = (unsigned char)*character;
    if ((high & ~7) && size > 2) {
        *string++ = 0xe0 | high >> 4;
        *string++ = (character[0] & 15) << 2 | ((unsigned char)character[1] >> 6 & 3) | 0x80;
        character++;
        *string++ = (*character & 63) | 0x80;
        *used = 3;
        return 0;
    }
    if (((high & 7) || character[1] < 0) && size > 1) {
        low = high & 7;
        low <<= 2;
        low |= (unsigned char)character[1] >> 6 & 3;
        *string++ = low | 0xc0;
        *string++ = (character[1] & 63) | 0x80;
        *used = 2;
        return 0;
    }
    if (size > 0) {
        *string = character[1] & 0x7f;
        *used = 1;
        return 0;
    }
    return -1;
}
