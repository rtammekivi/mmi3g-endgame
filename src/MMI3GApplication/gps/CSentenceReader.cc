/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-builtin */
/* asmtree-syms: strncat=0x0804b52c strlen=0x0804cc08 sscanf=0x0804b4d8 memset=0x0804b7cc */
extern "C" char *strncat(char *dst, const char *src, unsigned n);
extern "C" unsigned strlen(const char *text);
extern "C" void *memset(void *target, int value, unsigned size);
extern "C" int sscanf(const char *text, const char *format, ...);

extern const unsigned short bitMasks[] __asm__("d_0986f680");
extern const char hexadecimalFormat[] __asm__("s_0986f6ac");
extern const char floatFormat[] __asm__("s_0986f6b4");
extern const char decimalFormat[] __asm__("s_0986f6b8");

class CTextBuffer {
public:
    bool append(const char *text) __asm__("FUN_08e7d278");

private:
    int m_0;
    int m_size;
    char *m_text;
};

class CBase64Writer {
public:
    const char *finish() __asm__("FUN_08e7d614");
    void write(int value, int bits) __asm__("FUN_08e7d578");

private:
    char *m_text;
    int m_length;
    int m_size;
    int m_isValid;
    int m_pending;
    int m_bits;
};

class CSentenceReader {
public:
    int isValid() const __asm__("FUN_08e78818");
    void skipField() __asm__("FUN_08e7d9f4");
    void skipSpaces() __asm__("FUN_08e7d984");
    static int compare(CSentenceReader *reader, const char *left, const char *right, int length) __asm__("FUN_08e7de04");
    int readHexadecimalDigits(int amount) __asm__("FUN_08e7d778");
    int readDecimalDigits(int amount) __asm__("FUN_08e7d804");
    int readHexadecimal() __asm__("FUN_08e7da74");
    float readFloat() __asm__("FUN_08e7dad0");
    int readDecimal() __asm__("FUN_08e7db30");
    int readCharacter() __asm__("FUN_08e7db90");
    int peekCharacter() __asm__("FUN_08e7dbe0");
    char *readField(char *buffer, int size) __asm__("FUN_08e7dd4c");
    char *readQuotedText(char *buffer, int size) __asm__("FUN_08e7dc14");
    bool skipText(const char *text) __asm__("FUN_08e7de38");

private:
    const char *m_text;
    int m_length;
    int m_position;
    const char *m_delimiters;
    int m_isStrict;
    int m_isValid;
    int m_fieldAmount;
};

bool CTextBuffer::append(const char *text)
{
    if (!text)
        return false;
    int length = strlen(m_text);
    strncat(m_text, text, m_size - length - 1);
    m_text[m_size - 1] = 0;
    if ((int)strlen(text) >= m_size - length)
        return false;
    return true;
}

const char *CBase64Writer::finish()
{
    if (!m_isValid)
        return 0;
    if (m_bits > 0) {
        write(0, 7 - m_bits);
        if (m_length >= m_size) {
            m_isValid = 0;
            return 0;
        }
    }
    m_text[m_length] = 0;
    return m_text;
}

int CSentenceReader::readHexadecimal()
{
    if (!isValid())
        return 0;
    int value = 0;
    if (sscanf(m_text + m_position, hexadecimalFormat, &value) != 1) {
        m_isValid = 0;
        return 0;
    }
    skipField();
    return value;
}

float CSentenceReader::readFloat()
{
    if (!isValid())
        return 0;
    float value = 0;
    if (sscanf(m_text + m_position, floatFormat, &value) != 1) {
        m_isValid = 0;
        return 0;
    }
    skipField();
    return value;
}

int CSentenceReader::readDecimal()
{
    if (!isValid())
        return 0;
    int value = 0;
    if (sscanf(m_text + m_position, decimalFormat, &value) != 1 && m_isStrict) {
        m_isValid = 0;
        return 0;
    }
    skipField();
    return value;
}

int CSentenceReader::readCharacter()
{
    if (!isValid())
        return 0;
    char character = m_text[m_position];
    int result;
    if (character) {
        result = character;
        m_position++;
        m_fieldAmount++;
        skipSpaces();
    } else {
        m_isValid = result = 0;
    }
    return result;
}

int CSentenceReader::peekCharacter()
{
    if (!isValid())
        return 0;
    char character = m_text[m_position];
    int result;
    if (character)
        result = character;
    else
        m_isValid = result = 0;
    return result;
}

bool CSentenceReader::skipText(const char *text)
{
    if (text) {
        int length = strlen(text);
        if (compare(this, m_text + m_position, text, length) == 0) {
            m_position += length;
            skipSpaces();
            m_fieldAmount++;
            return true;
        }
    }
    return false;
}

int CSentenceReader::readHexadecimalDigits(int amount)
{
    if (!isValid())
        return 0;
    int value = 0;
    for (; amount; amount--) {
        if (m_position >= m_length) {
            m_isValid = 0;
            return 0;
        }
        value <<= 4;
        char character = m_text[m_position];
        if (character >= '0' && character <= '9')
            value += character - '0';
        else if (character >= 'A' && character <= 'F')
            value += character - 'A' + 10;
        else if (character >= 'a' && character <= 'f')
            value += character - 'a' + 10;
        m_position++;
    }
    m_fieldAmount++;
    return value;
}

int CSentenceReader::readDecimalDigits(int amount)
{
    if (!isValid())
        return 0;
    int value = 0;
    for (; amount; amount--) {
        if (m_position >= m_length) {
            m_isValid = 0;
            return 0;
        }
        char character = m_text[m_position];
        value *= 10;
        if (character >= '0' && character <= '9')
            value += character - '0';
        m_position++;
    }
    m_fieldAmount++;
    return value;
}

void CSentenceReader::skipSpaces()
{
    if (!isValid())
        return;
    while (m_text[m_position]) {
        int i = 0;
        bool isFound = false;
        for (; !isFound && m_delimiters[i]; i++)
            if (m_text[m_position] == m_delimiters[i])
                isFound = true;
        if (!isFound)
            return;
        m_position++;
        if (!m_isStrict)
            return;
    }
}

void CSentenceReader::skipField()
{
    if (!isValid())
        return;
    bool isFound = false;
    if (!m_text[m_position]) {
        m_isValid = 0;
        return;
    }
    while (m_text[m_position]) {
        for (int i = 0; !isFound && m_delimiters[i]; i++)
            if (m_text[m_position] == m_delimiters[i])
                isFound = true;
        if (isFound)
            break;
        m_position++;
    }
    m_fieldAmount++;
    skipSpaces();
}

void CBase64Writer::write(int value, int bits)
{
    if (!m_isValid)
        return;
    while (bits > 0) {
        int amount = bits > 16 ? 16 : bits;
        bits -= amount;
        m_pending |= (value & bitMasks[amount]) << m_bits;
        m_bits += amount;
        value >>= amount;
        while (m_bits > 6) {
            if (m_length + 1 == m_size) {
                m_isValid = 0;
                return;
            }
            m_text[m_length++] = (m_pending & 0x7f) + '%';
            m_pending >>= 7;
            m_bits -= 7;
        }
    }
}

char *CSentenceReader::readField(char *buffer, int size)
{
    memset(buffer, 0, size);
    if (!isValid())
        return 0;
    if (!m_text[m_position]) {
        m_isValid = 0;
        return 0;
    }
    int length = 0;
    while (m_text[m_position]) {
        int i = 0;
        bool isFound = false;
        for (; !isFound && m_delimiters[i]; i++)
            if (m_text[m_position] == m_delimiters[i])
                isFound = true;
        if (isFound)
            break;
        if (length < size - 1)
            buffer[length++] = m_text[m_position++];
        else
            m_position++;
    }
    skipField();
    buffer[length] = 0;
    return buffer;
}

char *CSentenceReader::readQuotedText(char *buffer, int size)
{
    memset(buffer, 0, size);
    if (!isValid())
        return 0;
    if (!m_text[m_position]) {
        m_isValid = 0;
        return 0;
    }
    while (m_text[m_position]) {
        if (m_text[m_position] == '"') {
            m_position++;
            break;
        }
        m_position++;
    }
    if (!m_text[m_position]) {
        m_isValid = 0;
        return 0;
    }
    bool isEscaped = false;
    int length = 0;
    do {
        if (!isEscaped && m_text[m_position] == '"') {
            skipField();
            return buffer;
        }
        if (length >= size) {
            m_isValid = 0;
            return 0;
        }
        if (isEscaped) {
            switch (m_text[m_position]) {
            case 'r':
                buffer[length++] = '\r';
                break;
            case 'n':
                buffer[length++] = '\n';
                break;
            case 't':
                buffer[length++] = '\t';
                break;
            case 'f':
                buffer[length++] = '\f';
                break;
            default:
                buffer[length++] = m_text[m_position];
                break;
            }
            m_position++;
            isEscaped = false;
        } else {
            if (m_text[m_position] == '\\')
                isEscaped = true;
            else
                buffer[length++] = m_text[m_position];
            m_position++;
        }
    } while (m_text[m_position]);
    m_isValid = 0;
    return 0;
}
