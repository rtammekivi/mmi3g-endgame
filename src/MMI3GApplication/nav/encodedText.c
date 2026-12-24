/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
unsigned short getTextChecksum(const unsigned char *data, int size) __asm__("FUN_09387508");

unsigned short getTextChecksum(const unsigned char *data, int size)
{
    unsigned short checksum = 0;
    if (data) {
        int left;
        for (left = size - 1; left != -1; left--) {
            int bit;
            checksum ^= *data++ << 8;
            for (bit = 0; bit < 8; bit++) {
                if (checksum & 0x8000)
                    checksum = checksum << 1 ^ 0x1021;
                else
                    checksum <<= 1;
            }
        }
    }
    return checksum;
}

int decodeWord(const char **text, unsigned *value) __asm__("FUN_09387200");

int decodeWord(const char **text, unsigned *value)
{
    int amount;
    *value = 0;
    for (amount = 0; amount <= 4;) {
        int digit = **text;
        if (digit == 'z') {
            *value = 0;
            (*text)++;
            return amount == 0 ? 0 : -1;
        }
        digit -= '!';
        if ((unsigned)digit > 84) {
            *value = 0;
            return -1;
        }
        *value = *value * 85 + digit;
        (*text)++;
        amount++;
    }
    return 0;
}

int decodeText(const char *text, char *target) __asm__("FUN_09387260");

int decodeText(const char *text, char *target)
{
    int size = -1;
    if (!text)
        return 0;
    while (*text) {
        unsigned value;
        if (decodeWord(&text, &value) < 0)
            return size;
        if (size == -1)
            size = 0;
        *target++ = value >> 24;
        *target++ = value >> 16;
        *target++ = value >> 8;
        *target++ = value;
        size += 4;
    }
    return size;
}
