/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 */
struct SMostPoint {
    unsigned int m_x;
    unsigned int m_y;
};

struct SMostRect {
    unsigned int m_left;
    unsigned int m_top;
    unsigned int m_right;
    unsigned int m_bottom;
};

struct SMostBlock {
    unsigned short m_length;
    const char *m_data;
};

struct SMostPalette {
    int m_0;
    unsigned char m_width;
    unsigned char m_height;
    unsigned int m_count;
    char m_colors[1][3];
};

struct SMostTexts {
    struct SEntry {
        char m_text[128];
        int m_id;
        int m_132;
    };

    enum { MAX_ENTRIES = 8 };

    SEntry m_entries[MAX_ENTRIES];
    int m_1088[2];
};

extern "C" void *memcpy(void *to, const void *from, unsigned int size);
extern "C" unsigned int strlen(const char *text);
void navAssert(int condition, const char *file, int line) __asm__("FUN_08e8ba78");
int getTextEncoding() __asm__("FUN_08277b88");
int getSpeedDataSize(const void *data) __asm__("FUN_08e9e2e4");
int packSpeedData(const void *data, char *buffer, unsigned int size) __asm__("FUN_08e9e2f8");
void putShort(char *buffer, unsigned int *position, unsigned int value) __asm__("FUN_08e9d45c");
void putInt(char *buffer, unsigned int *position, unsigned int value) __asm__("FUN_08e9d548");
int writeChar(char *buffer, unsigned int size, unsigned int *position, unsigned int value) __asm__("FUN_08e9d3fc");
int writeShort(char *buffer, unsigned int size, unsigned int *position, unsigned int value) __asm__("FUN_08e9d4e4");
int writeInt(char *buffer, unsigned int size, unsigned int *position, unsigned int value) __asm__("FUN_08e9d578");
int writeString(char *buffer, unsigned int size, unsigned int *position, int encoding, const char *text) __asm__("FUN_08e9d8fc");
int writeText(char *buffer, unsigned int size, unsigned int *position, const char *text) __asm__("FUN_08e9da00");
int writeEncodedText(char *buffer, unsigned int size, unsigned int *position, const char *text) __asm__("FUN_08e9d9a8");
int writePoint(char *buffer, unsigned int size, unsigned int *position, const SMostPoint *point) __asm__("FUN_08e9d5e0");
int writeRect(char *buffer, unsigned int size, unsigned int *position, const SMostRect *rect) __asm__("FUN_08e9d66c");
int writeInts(char *buffer, unsigned int size, unsigned int *position, const unsigned int *values) __asm__("FUN_08e9d718");
int writeBlock(char *buffer, unsigned int size, unsigned int *position, const SMostBlock *block) __asm__("FUN_08e9d79c");
int writePalette(char *buffer, unsigned int size, unsigned int *position, const SMostPalette *palette) __asm__("FUN_08e9d834");
int writeTexts(char *buffer, unsigned int size, unsigned int *position, const SMostTexts *texts, int isUnicode) __asm__("FUN_08e9da1c");
int writeSpeedData(char *buffer, unsigned int size, unsigned int *position, const void *data) __asm__("FUN_08e9e050");
void getShort(const unsigned char **position, unsigned short *value) __asm__("FUN_08e9dba8");
void getInt(const unsigned char **position, unsigned int *value) __asm__("FUN_08e9dcd4");
int readChar(const unsigned char *buffer, unsigned int size, const unsigned char **position, unsigned char *value) __asm__("FUN_08e9db28");
int readShort(const unsigned char *buffer, unsigned int size, const unsigned char **position, unsigned short *value) __asm__("FUN_08e9dbc8");
int readBlock(const unsigned char *buffer, unsigned int size, const unsigned char **position, SMostBlock *block) __asm__("FUN_08e9dc48");
int readInt(const unsigned char *buffer, unsigned int size, const unsigned char **position, unsigned int *value) __asm__("FUN_08e9dd04");
int readRect(const unsigned char *buffer, unsigned int size, const unsigned char **position, SMostRect *rect) __asm__("FUN_08e9dd84");
int readPoint(const unsigned char *buffer, unsigned int size, const unsigned char **position, SMostPoint *point) __asm__("FUN_08e9de30");
int readEnum(const unsigned char *buffer, unsigned int size, const unsigned char **position, int *value) __asm__("FUN_08e9dec4");
int readString(const unsigned char *buffer, unsigned int size, const unsigned char **position, int *encoding, const char **text) __asm__("FUN_08e9df4c");

extern const char qPlatformMostdevCollectNavsubsystemText[] __asm__("s_0987ee64");

#define MOST_ASSERT(condition, line) \
    if (!(condition)) \
        navAssert(0, qPlatformMostdevCollectNavsubsystemText, line)

void putShort(char *buffer, unsigned int *position, unsigned int value)
{
    buffer[(*position)++] = value >> 8;
    buffer[(*position)++] = value;
}

void putInt(char *buffer, unsigned int *position, unsigned int value)
{
    buffer[(*position)++] = value >> 24;
    buffer[(*position)++] = value >> 16;
    buffer[(*position)++] = value >> 8;
    buffer[(*position)++] = value;
}

int writePoint(char *buffer, unsigned int size, unsigned int *position, const SMostPoint *point)
{
    MOST_ASSERT(buffer, 0x499);
    MOST_ASSERT(position, 0x49b);
    if (*position + 8 > size)
        return 0;
    return writeInt(buffer, size, position, point->m_x) && writeInt(buffer, size, position, point->m_y);
}

int writeRect(char *buffer, unsigned int size, unsigned int *position, const SMostRect *rect)
{
    MOST_ASSERT(buffer, 0x2be);
    MOST_ASSERT(position, 0x2c0);
    if (*position + 16 > size)
        return 0;
    return writeInt(buffer, size, position, rect->m_left) && writeInt(buffer, size, position, rect->m_top)
        && writeInt(buffer, size, position, rect->m_right) && writeInt(buffer, size, position, rect->m_bottom);
}

int writeInts(char *buffer, unsigned int size, unsigned int *position, const unsigned int *values)
{
    MOST_ASSERT(buffer, 0x2a7);
    MOST_ASSERT(position, 0x2a9);
    if (*position + 16 > size)
        return 0;
    for (unsigned int i = 0; i < 4; i++) {
        if (!writeInt(buffer, size, position, values[i]))
            return 0;
    }
    return 1;
}

int writeBlock(char *buffer, unsigned int size, unsigned int *position, const SMostBlock *block)
{
    MOST_ASSERT(buffer, 0x4c0);
    MOST_ASSERT(position, 0x4c2);
    if (*position + block->m_length + 2 > size)
        return 0;
    int result = 0;
    if (writeShort(buffer, size, position, block->m_length)) {
        result = 1;
        memcpy(buffer + *position, block->m_data, block->m_length);
        *position += block->m_length;
    }
    return result;
}

int writePalette(char *buffer, unsigned int size, unsigned int *position, const SMostPalette *palette)
{
    unsigned int start = *position;
    bool result = true;
    result = result && writeChar(buffer, size, position, palette->m_width);
    result = result && writeChar(buffer, size, position, palette->m_height);
    result = result && writeInt(buffer, size, position, (unsigned char)palette->m_count);
    unsigned int length = palette->m_count * 3;
    if (result) {
        if (size > *position + length) {
            memcpy(buffer + *position, palette->m_colors, palette->m_count * 3);
            *position += length;
        } else {
            result = false;
        }
    }
    if (!result) {
        *position = start;
        return false;
    }
    return true;
}

int writeString(char *buffer, unsigned int size, unsigned int *position, int encoding, const char *text)
{
    MOST_ASSERT(buffer, 0xad);
    MOST_ASSERT(position, 0xaf);
    unsigned int length = 1;
    if (text)
        length = strlen(text) + 1;
    if (*position + length + 1 > size)
        return 0;
    buffer[(*position)++] = encoding;
    if (text) {
        memcpy(buffer + *position, text, length);
        *position += length;
    } else {
        buffer[(*position)++] = 0;
    }
    return 1;
}

int writeEncodedText(char *buffer, unsigned int size, unsigned int *position, const char *text)
{
    if (getTextEncoding() == 4)
        return writeString(buffer, size, position, 2, text);
    return writeString(buffer, size, position, 1, text);
}

int writeTexts(char *buffer, unsigned int size, unsigned int *position, const SMostTexts *texts, int isUnicode)
{
    MOST_ASSERT(buffer, 0x21a);
    MOST_ASSERT(position, 0x21c);
    unsigned int length = 4;
    unsigned int count = 0;
    while (__builtin_expect(texts->m_entries[count].m_id && count < SMostTexts::MAX_ENTRIES, 1)) {
        length += strlen(texts->m_entries[count].m_text) + 5;
        count++;
    }
    if (*position + length > size)
        return 0;
    putInt(buffer, position, count);
    for (unsigned int i = 0; i < count; i++) {
        putShort(buffer, position, (unsigned short)texts->m_entries[i].m_id);
        buffer[(*position)++] = 1;
        if (isUnicode)
            writeString(buffer, size, position, 2, texts->m_entries[i].m_text);
        else
            writeText(buffer, size, position, texts->m_entries[i].m_text);
    }
    return 1;
}

int readChar(const unsigned char *const buffer, const unsigned int size, const unsigned char **position, unsigned char *value)
{
    MOST_ASSERT(buffer, 0xf2);
    MOST_ASSERT(position, 0xf4);
    MOST_ASSERT(value, 0xf5);
    if (*position < buffer || *position + 1 > buffer + size)
        return 0;
    *value = **position;
    (*position)++;
    return 1;
}

int readShort(const unsigned char *const buffer, const unsigned int size, const unsigned char **position, unsigned short *value)
{
    MOST_ASSERT(buffer, 0x11d);
    MOST_ASSERT(position, 0x11f);
    MOST_ASSERT(value, 0x120);
    if (*position < buffer || *position + 2 > buffer + size)
        return 0;
    getShort(position, value);
    return 1;
}

int readBlock(const unsigned char *const buffer, const unsigned int size, const unsigned char **position, SMostBlock *block)
{
    unsigned short length;
    MOST_ASSERT(buffer, 0x1a0);
    MOST_ASSERT(position, 0x1a2);
    MOST_ASSERT(block, 0x1a3);
    if (!readShort(buffer, size, position, &length))
        return 0;
    block->m_length = length;
    block->m_data = (const char *)*position;
    *position += length;
    return 1;
}

void getInt(const unsigned char **position, unsigned int *value)
{
    const unsigned char *next = *position;
    unsigned int result = *next++;
    result = (result << 8) | *next++;
    result = (result << 8) | *next++;
    result = (result << 8) | *next++;
    *value = result;
    *position = next;
}

int readInt(const unsigned char *const buffer, const unsigned int size, const unsigned char **position, unsigned int *value)
{
    MOST_ASSERT(buffer, 0x14a);
    MOST_ASSERT(position, 0x14c);
    MOST_ASSERT(value, 0x14d);
    if (*position < buffer || *position + 4 > buffer + size)
        return 0;
    getInt(position, value);
    return 1;
}

int readRect(const unsigned char *const buffer, const unsigned int size, const unsigned char **position, SMostRect *rect)
{
    MOST_ASSERT(buffer, 0x18b);
    MOST_ASSERT(position, 0x18d);
    MOST_ASSERT(rect, 0x18e);
    if (*position < buffer || *position + 16 > buffer + size)
        return 0;
    readInt(buffer, size, position, &rect->m_left);
    readInt(buffer, size, position, &rect->m_top);
    readInt(buffer, size, position, &rect->m_right);
    readInt(buffer, size, position, &rect->m_bottom);
    return 1;
}

int readPoint(const unsigned char *const buffer, const unsigned int size, const unsigned char **position, SMostPoint *point)
{
    MOST_ASSERT(buffer, 0x17b);
    MOST_ASSERT(position, 0x17d);
    MOST_ASSERT(point, 0x17e);
    if (*position < buffer || *position + 8 > buffer + size)
        return 0;
    readInt(buffer, size, position, &point->m_x);
    readInt(buffer, size, position, &point->m_y);
    return 1;
}

int readEnum(const unsigned char *const buffer, const unsigned int size, const unsigned char **position, int *value)
{
    short number;
    MOST_ASSERT(buffer, 0x162);
    MOST_ASSERT(position, 0x164);
    MOST_ASSERT(value, 0x165);
    if (*position < buffer || *position + 2 > buffer + size)
        return 0;
    getShort(position, (unsigned short *)&number);
    *value = number;
    return 1;
}

int readString(const unsigned char *const buffer, const unsigned int size, const unsigned char **position, int *encoding, const char **text)
{
    unsigned char code;
    MOST_ASSERT(buffer, 0x1d8);
    MOST_ASSERT(position, 0x1da);
    MOST_ASSERT(text, 0x1db);
    MOST_ASSERT(encoding, 0x1dc);
    if (*position < buffer)
        return 0;
    if (!readChar(buffer, size, position, &code))
        return 0;
    *encoding = code;
    const unsigned char *end = buffer + size;
    const unsigned char *start = *position;
    *text = (const char *)start;
    const unsigned char *next = start;
    while (next < end && *next)
        next++;
    if (next < end) {
        *position = next + 1;
        return 1;
    }
    *position = next;
    return 0;
}

int writeSpeedData(char *buffer, unsigned int size, unsigned int *position, const void *data)
{
    MOST_ASSERT(buffer, 0x4d8);
    MOST_ASSERT(position, 0x4da);
    if (getSpeedDataSize(data) + *position > size)
        return 0;
    int length = packSpeedData(data, buffer + *position, size - *position);
    *position += length;
    return length != 0;
}
