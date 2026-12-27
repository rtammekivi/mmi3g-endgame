/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern const unsigned char utf8Lengths[] __asm__("d_09a011d0");

class CGMapStyleDB;
class CGMapObjectName;

struct SGMapTextInfo {
    unsigned short m_type;
    unsigned short m_length;
};

class CGMapTextTile {
public:
    virtual void tile0();
    virtual void tile1();
    virtual void tile2();
    virtual void tile3();
    virtual void tile4();
    virtual void tile5();
    virtual void tile6();
    virtual void tile7();
    virtual void tile8();
    virtual void tile9();
    virtual void tile10();
    virtual void tile11();
    virtual void tile12();
    virtual void tile13();
    virtual void tile14();
    virtual void tile15();
    virtual void tile16();
    virtual void tile17();
    virtual void tile18();
    virtual void tile19();
    virtual void tile20();
    virtual void tile21();
    virtual int readText(int object, int options, int size, char *text, SGMapTextInfo *info);
};

class CGMapTextTilePointer {
public:
    CGMapTextTile *tile() const { return *m_data; }

private:
    CGMapTextTile **m_data;
};

class CGMapTextBuffer {
public:
    virtual unsigned size();
    virtual void text1();
    virtual void text2();
    virtual unsigned *data();
};

enum { TextFirstLine = 4, TextSecondLine = 8, TextSize = 300 };

unsigned decodeUtf8(const char *from, unsigned *to, unsigned size) __asm__("FUN_092a18c8");
unsigned decodeText(int isUtf8, char *text, unsigned size, unsigned *to, unsigned length, int isLatin) __asm__("FUN_092a1980");
unsigned short readObjectName(const CGMapTextTilePointer &tile, int object, CGMapTextBuffer *buffer, int isUtf8, int isShort, SGMapTextInfo *info,
                              CGMapStyleDB *styles, int type) __asm__("FUN_092a1a0c");
unsigned readObjectText(const CGMapTextTilePointer &tile, int object, unsigned size, unsigned *to, int isUtf8, int isShort, SGMapTextInfo *info,
                        CGMapStyleDB *styles, int type) __asm__("FUN_092a1ac0");
void convertToLatin(char *text, int length) __asm__("FUN_092504a4");
int isLatinStyle(CGMapStyleDB *styles, int type, int length) __asm__("FUN_0926e324");

unsigned decodeUtf8(const char *from, unsigned *to, unsigned size)
{
    unsigned count = 0;
    if (((from != 0) & (to != 0)) != 0) {
        for (; *from && count < size - 1; count++) {
            unsigned char length = utf8Lengths[(unsigned char)*from];
            if (length > 1) {
                unsigned value = (char)(*from & (255 >> (length + 1)));
                length--;
                value <<= length * 6;
                length--;
                do {
                    value |= (*++from & 63) << (length * 6);
                } while (length-- != 0);
                *to++ = value;
            } else {
                *to++ = *from;
            }
            from++;
        }
        *to = 0;
    }
    return count;
}

unsigned decodeText(int isUtf8, char *text, unsigned size, unsigned *to, unsigned length, int isLatin)
{
    unsigned count = 0;
    if (((to != 0) & (size != 0)) != 0) {
        if (text) {
            *to = 0;
            if (isUtf8) {
                count = decodeUtf8(text, to, size);
            } else {
                if (!isLatin)
                    convertToLatin(text, 0);
                unsigned i = 0;
                unsigned *next = to;
                do {
                    *next++ = (unsigned char)text[i];
                    if (!text[i])
                        break;
                    i++;
                } while (i < size);
                count = (unsigned short)i;
                if (count >= size)
                    count = size - 1;
                to[size - 1] = 0;
            }
        }
    }
    return count;
}

unsigned short readObjectName(const CGMapTextTilePointer &tile, int object, CGMapTextBuffer *buffer, int isUtf8, int isShort, SGMapTextInfo *const info,
                              CGMapStyleDB *styles, int type)
{
    char text[TextSize];
    int options = isUtf8 ? 0 : TextFirstLine;
    unsigned short count = 0;
    int allOptions = options;
    if (isShort)
        allOptions |= TextSecondLine;
    if (tile.tile()->readText(object, allOptions, TextSize, text, info)) {
        unsigned length = info->m_length;
        int isLatin = isLatinStyle(styles, type, length);
        count = decodeText(isUtf8, text, buffer->size(), buffer->data(), length, isLatin);
    }
    return count;
}

unsigned readObjectText(const CGMapTextTilePointer &tile, int object, unsigned size, unsigned *to, int isUtf8, int isShort, SGMapTextInfo *const info,
                        CGMapStyleDB *styles, int type)
{
    unsigned count = 0;
    if (((to != 0) & (size != 0)) != 0) {
        char text[TextSize];
        *to = 0;
        int options = isShort ? TextFirstLine | TextSecondLine : TextFirstLine;
        if (tile.tile()->readText(object, options, TextSize, text, info))
            count = decodeText(isUtf8, text, size, to, info->m_length, isLatinStyle(styles, type, 0));
    }
    return count;
}
