/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
typedef struct {
    char *m_position;
    int m_space;
} SAscii85Buffer;

typedef void (*Ascii85Writer)(char character, void *context);

void encodeAscii85Group(unsigned value, char *digits, unsigned *amount) __asm__("FUN_08e83e48");
void writeAscii85Group(Ascii85Writer writer, void *context, unsigned value) __asm__("FUN_08e83e94");
void writeAscii85(Ascii85Writer writer, void *context, const void *data, unsigned size) __asm__("FUN_08e83f08");
void writeAscii85Character(char character, void *buffer) __asm__("FUN_08e83ee0");
void encodeAscii85(char *text, unsigned textSize, const void *data, unsigned size) __asm__("FUN_08e83fb4");

void encodeAscii85Group(unsigned value, char *digits, unsigned *amount)
{
    if (!value) {
        *digits = 'z';
        *amount = 1;
        return;
    }
    *amount = 5;
    char *digit = digits + 5;
    do {
        *--digit = value % 85 + '!';
        value /= 85;
    } while (digit != digits);
}

void writeAscii85Group(Ascii85Writer writer, void *context, unsigned value)
{
    char digits[8];
    unsigned amount;
    encodeAscii85Group(value, digits, &amount);
    for (unsigned index = 0; index < amount; index++)
        writer(digits[index], context);
}

void writeAscii85(Ascii85Writer writer, void *context, const void *data, unsigned size)
{
    const unsigned char *bytes = data;
    unsigned value;
    int amount;
    while (size > 3) {
        value = *bytes++;
        value <<= 8;
        value += *bytes++;
        value <<= 8;
        value += *bytes++;
        value <<= 8;
        value += *bytes++;
        writeAscii85Group(writer, context, value);
        size -= 4;
    }
    if (size) {
        value = 0;
        amount = 0;
        while (size && amount <= 3) {
            value = (value << 8) + *bytes++;
            size--;
            amount++;
        }
        for (; amount <= 3; amount++)
            value <<= 8;
        writeAscii85Group(writer, context, value);
    }
}

void encodeAscii85(char *text, unsigned textSize, const void *data, unsigned size)
{
    if (text && textSize) {
        SAscii85Buffer buffer;
        buffer.m_position = text;
        buffer.m_space = textSize;
        writeAscii85(writeAscii85Character, &buffer, data, size);
        writeAscii85Character(0, &buffer);
        text[textSize - 1] = 0;
    }
}
