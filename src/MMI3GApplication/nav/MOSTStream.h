#ifndef MOSTSTREAM_H
#define MOSTSTREAM_H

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

#endif
