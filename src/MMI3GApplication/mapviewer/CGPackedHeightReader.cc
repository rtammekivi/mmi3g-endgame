/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */

template <class Result, class Value, int bits>
inline Result readPackedHeight(const unsigned char *data, unsigned int index)
{
    unsigned int position = index * bits;
    unsigned int shift = 32 - bits - (position & 7);
    Value value = data[position >> 3];
    value <<= shift;
    return value >> (32 - bits);
}

#define PACKED_HEIGHT_READER(name, symbol, Result, Value, bits)        \
    Result name(const unsigned char *data, unsigned int index) __asm__(symbol); \
    Result name(const unsigned char *data, unsigned int index)         \
    {                                                                  \
        return (Result)readPackedHeight<int, Value, bits>(data, index);\
    }

PACKED_HEIGHT_READER(readUnsignedBit, "FUN_0935534e", short, unsigned int, 1)
PACKED_HEIGHT_READER(readUnsignedFlag, "FUN_09355376", short, unsigned int, 1)
PACKED_HEIGHT_READER(readSignedBit, "FUN_09355444", short, int, 1)
PACKED_HEIGHT_READER(readSignedPair, "FUN_0935546c", short, int, 2)
PACKED_HEIGHT_READER(readSignedNibble, "FUN_09355496", short, int, 4)
PACKED_HEIGHT_READER(readUnsignedBitAsWord, "FUN_093557e6", unsigned short, unsigned int, 1)
PACKED_HEIGHT_READER(readUnsignedFlagAsWord, "FUN_0935580e", unsigned short, unsigned int, 1)
PACKED_HEIGHT_READER(readSignedBitAsWord, "FUN_093558e2", unsigned short, int, 1)
PACKED_HEIGHT_READER(readSignedPairAsWord, "FUN_0935590a", unsigned short, int, 2)
PACKED_HEIGHT_READER(readSignedNibbleAsWord, "FUN_09355934", unsigned short, int, 4)
