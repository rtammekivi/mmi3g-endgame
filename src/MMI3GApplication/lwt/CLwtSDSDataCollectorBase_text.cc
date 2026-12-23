/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: strlen=0x0804cc08 strncmp=0x0804b0cc __lshrdi3=0x093caae0 _Ctype=0x09a610f0 */
#include "CLwtSDSDataCollector.h"
#include "lwtTracing.h"

extern "C" {
unsigned strlen(const char *text);
int strncmp(const char *first, const char *second, unsigned size);
extern const short *_Ctype;
}

inline int isSpace(int character)
{
    return _Ctype[character] & 32;
}

inline int isBlank(int character)
{
    return _Ctype[character] & 0x144;
}

int utf8ToWide(char *wide, const char *text, int size) __asm__("FUN_08e7e708");
int litToWide(const char *text, char *wide, int size) __asm__("FUN_08e7e7dc");

extern const char s_convertFailed[] __asm__("s_0991e6a0");

int CLwtSDSDataCollectorBase::encodeIdentifier(char *text, unsigned size, unsigned long long identifier)
{
    int result = 0;
    if ((text && size > 6) != 0) {
        char *target = &text[7];
        result = 1;
        *target = 0;
        identifier <<= 2;
        for (int i = 0; i < 7; i++) {
            int digit = (int)identifier & 63;
            if (digit < 26) {
                *--target = digit + 'A';
            } else {
                digit -= 26;
                if (digit < 26) {
                    *--target = digit + 'a';
                } else {
                    digit -= 26;
                    if (digit < 10)
                        *--target = digit + '0';
                    else if (digit == 10)
                        *--target = '+';
                    else if (digit == 11)
                        *--target = '/';
                    else
                        result = 0;
                }
            }
            identifier >>= 6;
        }
    }
    return result;
}

unsigned long long CLwtSDSDataCollectorBase::decodeIdentifier(const char *text, int unusedBits)
{
    unsigned long long identifier = 0;
    if (text) {
        for (; *text; text++) {
            unsigned char digit = *text;
            if ((unsigned char)(digit - 'A') < 26)
                digit -= 'A';
            else if ((unsigned char)(digit - 'a') < 26)
                digit -= 'a' - 26;
            else if ((unsigned char)(digit - '0') < 10)
                digit += 52 - '0';
            else if (digit == '+')
                digit = 62;
            else if (digit == '/')
                digit = 63;
            else if ((digit == ' ' || digit == '\t') != 0)
                continue;
            else
                return 0;
            identifier |= digit & 63;
            identifier <<= 6;
        }
        identifier >>= unusedBits + 6;
    }
    return identifier;
}

int CLwtSDSDataCollectorBase::convertToUtf8(char *text, int size, char *buffer, int bufferSize)
{
    int result = 1;
    if (text) {
        if (litToWide(text, buffer, bufferSize / 4) == -1 || utf8ToWide(buffer, text, size) == -1) {
            result = 0;
            lwtTrace(lwtTraceInfo, s_convertFailed);
        }
    }
    return result;
}

static inline bool isSet(int flag)
{
    if (flag)
        return true;
    return false;
}

int formatPhoneme(char *text, int size, const char *phoneme, unsigned flags, const char *separator)
{
    int result = 0;
    char *target = text;
    if (text) {
        bool isQuoted = isSet(flags & 1);
        bool isEmptyQuoted = isSet(flags >> 1 & 1);
        bool isQuoteEscaped = isSet(flags >> 2 & 1);
        bool isSemicolonEscaped = isSet(flags >> 3 & 1);
        bool isSpaceEscaped = isSet(flags >> 4 & 1);
        bool isMarkBlank = isSet(flags >> 5 & 1);
        bool isMarkUsed = isSet(flags >> 6 & 1);
        bool isQuoteReplaced = isSet(flags >> 7 & 1);
        bool isBackslashEscaped = isSet(flags >> 8 & 1);
        *text = 0;
        if (!phoneme || !*phoneme) {
            if (isEmptyQuoted && (unsigned)size > 2) {
                *target++ = '"';
                *target++ = '"';
            }
        } else {
            int length = separator ? strlen(separator) : 0;
            const char *source = phoneme;
            int character = -75;
            bool isAfterMark = isMarkUsed;
            if (isQuoted)
                *target++ = '"';
            while (*source && target < text + size - 1) {
                if ((separator && character == -75) != 0) {
                    if (!strncmp(source, separator, length))
                        source += length;
                }
                character = *source++;
                if (!isAfterMark || !isSpace(character)) {
                    isAfterMark = false;
                    if (isMarkUsed && character == -75)
                        isAfterMark = true;
                    switch (character) {
                    case '"':
                        if (isQuoteEscaped && (source == phoneme || isQuoted))
                            *target++ = '\\';
                        else if (isQuoteReplaced)
                            character = '\'';
                        break;
                    case ';':
                        if (isSemicolonEscaped)
                            *target++ = '\\';
                        break;
                    case ' ':
                        if (isSpaceEscaped) {
                            *target++ = '|';
                            character = '|';
                        }
                        break;
                    case -75:
                        if (isMarkBlank)
                            character = ' ';
                        break;
                    case '\\':
                        if (isBackslashEscaped)
                            *target++ = character;
                        break;
                    }
                    *target++ = character;
                } else {
                    if (!*source)
                        break;
                    if (isBlank(*source))
                        source++;
                }
            }
            if (isQuoted && target < text + size - 1)
                *target++ = '"';
        }
        *target = 0;
        result = strlen(text);
    }
    return result;
}
