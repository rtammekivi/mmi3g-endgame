/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */

class CBitmapBitReader {
public:
    static void readUnsignedPairs(const unsigned char *data, unsigned index, int, int count, void *target, int stride)
        __asm__("FUN_0924ab36");
    static void readUnsignedNibbles(const unsigned char *data, unsigned index, int, int count, void *target, int stride)
        __asm__("FUN_0924ab84");
    static void readSignedPairs(const unsigned char *data, unsigned index, int, int count, void *target, int stride)
        __asm__("FUN_0924ac86");
    static void readSignedNibbles(const unsigned char *data, unsigned index, int, int count, void *target, int stride)
        __asm__("FUN_0924acd4");
};

template <typename Value, int Bits>
inline void readPacked(const unsigned char *data, unsigned index, int count, void *target, int stride)
{
    index *= Bits;
    unsigned position = index & 7;
    char *output = static_cast<char *>(target);
    data += index >> 3;
    unsigned bits = *data;
    while (count) {
        *reinterpret_cast<unsigned short *>(output) =
            static_cast<Value>(bits << (32 - Bits - position)) >> (32 - Bits);
        output += stride;
        count--;
        position += Bits;
        if (position > 7) {
            bits = *++data;
            position -= 8;
        }
    }
}

void CBitmapBitReader::readUnsignedPairs(const unsigned char *data, unsigned index, int, int count, void *target,
                                         int stride)
{
    readPacked<unsigned, 2>(data, index, count, target, stride);
}

void CBitmapBitReader::readUnsignedNibbles(const unsigned char *data, unsigned index, int, int count, void *target,
                                           int stride)
{
    readPacked<unsigned, 4>(data, index, count, target, stride);
}

void CBitmapBitReader::readSignedPairs(const unsigned char *data, unsigned index, int, int count, void *target,
                                       int stride)
{
    readPacked<int, 2>(data, index, count, target, stride);
}

void CBitmapBitReader::readSignedNibbles(const unsigned char *data, unsigned index, int, int count, void *target,
                                         int stride)
{
    readPacked<int, 4>(data, index, count, target, stride);
}
