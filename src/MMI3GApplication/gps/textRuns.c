/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct SBitReader {
    const unsigned char *m_text;
    int m_isValid;
    unsigned m_bits;
    int m_bitAmount;
};

char *compressRuns(char *text, int *length) __asm__("FUN_08e7d660");
int readBits(struct SBitReader *reader, unsigned *value, int amount) __asm__("FUN_08e7df3a");
char *expandRuns(const char *text, char *buffer, int size, int *length) __asm__("FUN_08e7dff6");

char *compressRuns(char *text, int *length)
{
    int source = 0;
    int target = 0;
    if (!text)
        return 0;
    while (text[source]) {
        int amount = 1;
        while (text[source + amount] && text[source] == text[source + amount])
            amount++;
        while (amount > 0) {
            if (amount > 1 && text[source] == '%') {
                int part = amount > 15 ? 15 : amount;
                text[target++] = part + 0xa8;
                source += part;
                amount -= part;
            } else if (amount == 3) {
                char character = text[source];
                text[target++] = 0xa8;
                text[target++] = character;
                source += 3;
                amount = 0;
            } else if (amount > 3) {
                int part = amount > 19 ? 19 : amount;
                char character = text[source];
                text[target++] = 0xa9;
                text[target++] = character;
                text[target++] = ((part - 4) & 0x7f) + '%';
                source += part;
                amount -= part;
            } else {
                text[target++] = text[source++];
                amount--;
            }
        }
    }
    text[target] = 0;
    if (length)
        *length = target;
    return text;
}

int readBits(struct SBitReader *reader, unsigned *value, int amount)
{
    unsigned result;
    int shift;
    if (!reader)
        return -1;
    if (!value || amount <= 0 || amount > 32 || !reader->m_isValid) {
        reader->m_isValid = 0;
        return -1;
    }
    shift = 0;
    result = 0;
    for (;;) {
        unsigned character;
        int available = reader->m_bitAmount;
        if (available >= amount) {
            result |= (reader->m_bits & ((1 << amount) - 1)) << shift;
            reader->m_bitAmount -= amount;
            reader->m_bits >>= amount;
            *value = result;
            return 0;
        }
        if (available > 0) {
            result |= reader->m_bits << shift;
            shift += available;
            amount -= available;
            reader->m_bitAmount = 0;
            reader->m_bits = 0;
        }
        character = *reader->m_text;
        if (character >= '%') {
            character -= '%';
            if (character > 0x7f) {
                reader->m_isValid = 0;
                return -1;
            }
            reader->m_bits |= character << reader->m_bitAmount;
            reader->m_text++;
            reader->m_bitAmount += 7;
        } else {
            reader->m_isValid = 0;
            return -1;
        }
    }
}

char *expandRuns(const char *text, char *buffer, int size, int *length)
{
    int source = 0;
    int target = 0;
    if (!text)
        return 0;
    while (text[source]) {
        if (text[source] == (char)0xa8) {
            char character;
            int amount = 3;
            character = text[++source];
            source++;
            while (amount-- > 0) {
                if (target < size)
                    buffer[target] = character;
                target++;
            }
        } else if (text[source] == (char)0xa9) {
            char character;
            int amount;
            character = text[++source];
            amount = (unsigned char)text[++source] - '%' + 4;
            source++;
            while (amount-- > 0) {
                if (target < size)
                    buffer[target] = character;
                target++;
            }
        } else if ((unsigned char)text[source] > 0xa9) {
            int amount = (unsigned char)text[source++] - 0xa8;
            while (amount-- > 0) {
                if (target < size)
                    buffer[target] = '%';
                target++;
            }
        } else {
            if (target < size)
                buffer[target] = text[source];
            target++;
            source++;
        }
    }
    if (length)
        *length = target;
    if (target < size) {
        buffer[target] = 0;
        return buffer;
    }
    return 0;
}
