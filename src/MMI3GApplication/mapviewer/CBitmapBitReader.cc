/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */

class CBitmapBitReader {
public:
    static void readUnsigned(const unsigned char *data, unsigned bit, int, int count, void *target, int stride)
        __asm__("FUN_0924aa9e");
    static void readFlags(const unsigned char *data, unsigned bit, int, int count, void *target, int stride)
        __asm__("FUN_0924aaea");
    static void readSigned(const unsigned char *data, unsigned bit, int, int count, void *target, int stride)
        __asm__("FUN_0924ac3e");
};

void CBitmapBitReader::readUnsigned(const unsigned char *data, unsigned bit, int, int count, void *target, int stride)
{
    unsigned position = bit & 7;
    char *output = static_cast<char *>(target);
    data += bit >> 3;
    unsigned bits = *data;
    while (count) {
        *(unsigned short *)output = (bits << (31 - position)) >> 31;
        output += stride;
        count--;
        if (++position > 7) {
            bits = *++data;
            position -= 8;
        }
    }
}

void CBitmapBitReader::readFlags(const unsigned char *data, unsigned bit, int, int count, void *target, int stride)
{
    unsigned position = bit & 7;
    char *output = static_cast<char *>(target);
    data += bit >> 3;
    unsigned bits = *data;
    while (count) {
        *(unsigned short *)output = (bits << (31 - position)) >> 31;
        output += stride;
        count--;
        if (++position > 7) {
            bits = *++data;
            position -= 8;
        }
    }
}

void CBitmapBitReader::readSigned(const unsigned char *data, unsigned bit, int, int count, void *target, int stride)
{
    unsigned position = bit & 7;
    char *output = static_cast<char *>(target);
    data += bit >> 3;
    unsigned bits = *data;
    while (count) {
        *(short *)output = ((int)bits << (31 - position)) >> 31;
        output += stride;
        count--;
        if (++position > 7) {
            bits = *++data;
            position -= 8;
        }
    }
}
