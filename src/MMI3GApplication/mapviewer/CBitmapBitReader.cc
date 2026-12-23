/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */

class CBitmapBitReader {
public:
    static void readZero(const unsigned char *data, unsigned bit, const short *end, int count, void *target,
                         int stride) __asm__("FUN_0924aa70");
    static void readConstant(const unsigned char *data, unsigned bit, const short *end, int count, void *target,
                             int stride) __asm__("FUN_0924aa86");
    static void readUnsigned(const unsigned char *data, unsigned bit, int, int count, void *target, int stride)
        __asm__("FUN_0924aa9e");
    static void readFlags(const unsigned char *data, unsigned bit, int, int count, void *target, int stride)
        __asm__("FUN_0924aaea");
    static void readSigned(const unsigned char *data, unsigned bit, int, int count, void *target, int stride)
        __asm__("FUN_0924ac3e");
};

void CBitmapBitReader::readZero(const unsigned char *, unsigned, const short *, int count, void *target, int stride)
{
    char *output = static_cast<char *>(target);
    while (count) {
        *(unsigned short *)output = 0;
        output += stride;
        count--;
    }
}

void CBitmapBitReader::readConstant(const unsigned char *, unsigned, const short *end, int count, void *target,
                                    int stride)
{
    short value = *--end;
    char *output = static_cast<char *>(target);
    while (count) {
        *(unsigned short *)output = value;
        output += stride;
        count--;
    }
}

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
