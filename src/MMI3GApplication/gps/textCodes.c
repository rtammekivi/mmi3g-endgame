/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct STextEncoding;

struct STextReader {
    const char *m_text;
    int m_pending;
    int m_mode;
};

int readCharacter(const char *text, int *length) __asm__("FUN_08e7e500");
int toUnicode(unsigned char character) __asm__("FUN_08e7e660");
int fromUnicode(int code, unsigned char *character) __asm__("FUN_08e7e670");
int composeCharacter(int code, int *result, int *pending, int mode) __asm__("FUN_08e801f8");

int utf8ToCodes(const char *text, int *codes, int size) __asm__("FUN_08e7e694");
int latinToCodes(const char *text, int *codes, int size) __asm__("FUN_08e7e7dc");
int codesToLatin(const int *codes, unsigned char *text, int size) __asm__("FUN_08e7e848");
int readNextCode(struct STextReader *reader) __asm__("FUN_08e7e8d8");

int utf8ToCodes(const char *text, int *codes, int size)
{
    int position;
    int amount;
    if (text == 0 || codes == 0)
        return -1;
    position = 0;
    amount = 0;
    while (amount < size) {
        int length;
        int code = readCharacter(text + position, &length);
        if (code == -1)
            return -1;
        codes[amount++] = code;
        if (code == 0)
            return amount;
        position += length;
    }
    return -1;
}

int latinToCodes(const char *text, int *codes, int size)
{
    int position;
    int amount;
    if (text == 0 || codes == 0)
        return -1;
    position = 0;
    amount = 0;
    while (amount < size) {
        const unsigned char *character = (const unsigned char *)(position++ + (int)text);
        int code = toUnicode(*character);
        codes[amount++] = code;
        if (code == 0)
            return amount;
    }
    return -1;
}

int codesToLatin(const int *codes, unsigned char *text, int size)
{
    int amount;
    if (text == 0 || codes == 0)
        return -1;
    amount = 0;
    while (amount < size) {
        int code = fromUnicode(codes[amount], &text[amount++]);
        if (code == -1)
            return -1;
        if (code == 0)
            return amount;
    }
    return -1;
}

int readNextCode(struct STextReader *reader)
{
    int result = -1;
    do {
        int length;
        int code;
        if (reader->m_pending != -1) {
            reader->m_pending = -1;
            return -1;
        }
        code = readCharacter(reader->m_text, &length);
        if (code == -1)
            return -1;
        if (code == 0)
            return 0;
        reader->m_text += length;
        if (composeCharacter(code, &result, &reader->m_pending, reader->m_mode) < 0)
            return -1;
    } while (result == -1);
    return result;
}
