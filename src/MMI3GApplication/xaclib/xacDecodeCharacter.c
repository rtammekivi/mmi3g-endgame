/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

int xacDecodeCharacter(char *character, const char *string, int *size) __asm__("FUN_08286622");

int xacDecodeCharacter(char *character, const char *string, int *size)
{
    if (!character || !size || !string)
        return -1;
    if (*string >= 0) {
        *character++ = 0;
        *character = *string & 127;
        *size = 1;
    } else if (((unsigned char)*string & 0xe0) == 0xc0) {
        *character++ = (unsigned char)*string >> 2 & 7;
        *character = (unsigned char)string[0] << 8 >> 2 | (string[1] & 63);
        *size = 2;
    } else if (((unsigned char)*string & 0xf0) == 0xe0) {
        character[0] = (unsigned char)string[0] << 4 | (string[1] >> 2 & 15);
        character[1] = (unsigned char)string[1] << 8 >> 2 | (unsigned char)string[2] >> 2;
        *size = 3;
    } else {
        *size = 0;
    }
    return 0;
}
