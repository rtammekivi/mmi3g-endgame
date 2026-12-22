#ifndef CISLITTEXT_H
#define CISLITTEXT_H

#pragma interface

extern const char s_emptyLitText[] __asm__("s_09827b00");

int compareLitText(const char *first, const char *second) __asm__("FUN_08cd0150");
int compareLitText(const char *first, const char *second, int size) __asm__("FUN_08cd0178");
int compareLitTextUntil(const char *first, const char *second, char terminator) __asm__("FUN_08cd01b4");
int copyLitText(char *target, const char *source, int size) __asm__("FUN_08cd01ec");
int containsLitCharacter(const char *text, int character) __asm__("FUN_08cd0370");
int appendLitText(char *target, const char *source) __asm__("FUN_08cd314c");
int isLitTextAttribute(unsigned type) __asm__("FUN_08cd05c0");
int isLitSearchAttribute(unsigned type) __asm__("FUN_08cd05ec");
const char *getLitDirectionName(unsigned direction) __asm__("FUN_08ccef34");

class CISLitRectangle {
public:
    int getDistance(int x, int y) const __asm__("FUN_08cd060c");

    int m_layer;
    int m_type;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
};

class CISLitRange {
public:
    CISLitRange() {}
    int extend(int start, int length) __asm__("FUN_08ccff80");
    int cut(int *start, unsigned short *length) const __asm__("FUN_08ccffce");

    int m_start;
    unsigned short m_length;
};

struct CISLitColumnText {
    char m_text[120];
};

class CISLitColumns {
public:
    enum { ColumnAmount = 34 };

    int getLastUsed(int amount) const __asm__("FUN_08ccdd00");

    char m_header[16];
    CISLitColumnText m_columns[ColumnAmount];
};

class CISLitLocation {
public:
    CISLitLocation();
    CISLitLocation(int block, unsigned short index);
    void reset() __asm__("FUN_08cc734a");
    bool isNull() const { return m_block < 0; }
    int getBlock() const { return m_block; }

    int m_block;
    short m_index;
};

struct CISLitLocationList {
    int m_type;
    short m_amount;
    short m_indices[1];
};

int containsLitLocation(const CISLitLocation *location, const CISLitLocation *locations, int amount) __asm__("FUN_08cd3118");

struct CISLitTypedRange : public CISLitRange {
    unsigned char m_type;
    short m_index;
};

int addLitRange(int start, unsigned short length, unsigned type, int *amount, int maximum, CISLitTypedRange *ranges) __asm__("FUN_08cd0034");
void copyLitTextRotated(const char *source, char *target, int size, int separator) __asm__("FUN_08cd0238");
void swapLitTextWords(char *text, int separator) __asm__("FUN_08cd02d4");
int decodeUtf8(const unsigned char **text) __asm__("FUN_08cd040e");
int convertToUtf8(const char *source, char *target, int size) __asm__("FUN_08cd0508");

#endif
