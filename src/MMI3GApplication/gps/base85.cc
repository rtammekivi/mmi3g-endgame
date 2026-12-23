/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
typedef void (*TCharacterWriter)(char character, void *target);

struct STextTarget {
    char *m_text;
    unsigned m_size;
};

void addToChecksum(const char *data, int length, char *sum, char *sumOfSums) __asm__("FUN_08e7c118");
void encodeGroup(unsigned value, char *text, unsigned *length) __asm__("FUN_08e7c80c");
void writeGroup(TCharacterWriter write, void *target, unsigned value) __asm__("FUN_08e7c858");
void writeEncoded(TCharacterWriter write, void *target) __asm__("FUN_08e7c8cc");
void writeToText(char character, void *target) __asm__("FUN_08e7c8a4");
void encodeToText(char *text, unsigned size) __asm__("FUN_08e7c978");

void addToChecksum(const char *data, int length, char *sum, char *sumOfSums)
{
    for (int i = 0; i < length; i++) {
        *sum += data[i];
        *sumOfSums += *sum;
    }
}

void encodeGroup(unsigned value, char *text, unsigned *length)
{
    if (value == 0) {
        *text = 'z';
        *length = 1;
        return;
    }
    *length = 5;
    char *position = text + 5;
    do {
        *--position = value % 85 + '!';
        value /= 85;
    } while (position != text);
}

void writeGroup(TCharacterWriter write, void *target, unsigned value)
{
    char text[8];
    unsigned length;
    encodeGroup(value, text, &length);
    for (unsigned i = 0; i < length; i++)
        write(text[i], target);
}

void encodeToText(char *text, unsigned size)
{
    int isTextGiven = text != 0;
    int isSizeGiven = size != 0;
    if (isTextGiven & isSizeGiven) {
        STextTarget target = {text, size};
        writeEncoded(writeToText, &target);
        writeToText(0, &target);
        text[size - 1] = 0;
    }
}
