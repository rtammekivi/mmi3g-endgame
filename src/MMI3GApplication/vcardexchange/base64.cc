/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CBase64SourceC1ER15CHBMemoryBuffer=0x088a92b4 _ZN14CBase64EncodedC1ER15CHBMemoryBuffer=0x088a9488 */

#pragma interface

#include "../addressbook/CAddressbookEntry.h"

extern const char encodeTable[] __asm__("s_09692030");
extern const char blockText[] __asm__("s_09692074");

class CHBMemoryBuffer {
public:
    unsigned available() const { return m_size > m_position ? m_size - m_position : 0; }
    int get(unsigned char &character) __asm__("FUN_0805e960");

private:
    int m_0[4];
    unsigned m_size;
    unsigned m_position;
};

class CBase64Source {
public:
    CBase64Source(CHBMemoryBuffer &buffer);
    ~CBase64Source() {}
    int atEnd() const __asm__("FUN_088a9308");
    unsigned char get() __asm__("FUN_088a92c8");

private:
    CHBMemoryBuffer *m_buffer;
    int m_atEnd;
};

class CBase64Encoded {
public:
    CBase64Encoded(CHBMemoryBuffer &buffer);
    ~CBase64Encoded() {}
    bool atEnd() const __asm__("FUN_088a94c2") __attribute__((pure));
    int get() __asm__("FUN_088a949c");

private:
    CHBMemoryBuffer *m_buffer;
    int m_atEnd;
};

void encodeBase64(CHBMemoryBuffer &source, CHBString &target, unsigned lineLength) __asm__("FUN_088a9318");
void decodeBase64(CHBMemoryBuffer &source, CHBMemoryStream &target) __asm__("FUN_088a94d4");

unsigned char CBase64Source::get()
{
    unsigned char character = 0;
    if (m_buffer->available() != 0)
        m_buffer->get(character);
    else
        m_atEnd = 1;
    return character;
}

static inline void encodeBlock(const unsigned char *in, unsigned char *out, int length)
{
    out[0] = encodeTable[in[0] >> 2];
    out[1] = encodeTable[((in[0] & 0x03) << 4) | ((in[1] & 0xf0) >> 4)];
    out[2] = length > 1 ? encodeTable[((in[1] & 0x0f) << 2) | ((in[2] & 0xc0) >> 6)] : '=';
    out[3] = length > 2 ? encodeTable[in[2] & 0x3f] : '=';
}

static inline void decodeBlock(const unsigned char *in, unsigned char *out)
{
    out[0] = in[0] << 2 | in[1] >> 4;
    out[1] = in[1] << 4 | in[2] >> 2;
    out[2] = ((in[2] << 6) & 0xc0) | in[3];
}

void encodeBase64(CHBMemoryBuffer &source, CHBString &target, unsigned lineLength)
{
    unsigned char in[3];
    unsigned char out[4];
    unsigned blocks = 0;
    CHBString text;
    CBase64Source reader(source);
    while (!reader.atEnd()) {
        int length = 0;
        for (unsigned i = 0; i < 3; i++) {
            in[i] = reader.get();
            if (!reader.atEnd())
                length++;
            else
                in[i] = 0;
        }
        if (length) {
            encodeBlock(in, out, length);
            text.format(blockText, out[0], out[1], out[2], out[3]);
            target += text;
            blocks++;
        }
        if (blocks >= lineLength / 4 || reader.atEnd())
            blocks = 0;
    }
}

extern const char decodeTable[] __asm__("s_09691fdc");

void decodeBase64(CHBMemoryBuffer &source, CHBMemoryStream &target)
{
    unsigned char in[4];
    unsigned char out[3];
    CBase64Encoded reader(source);
    while (!reader.atEnd()) {
        int length = 0;
        for (unsigned i = 0; i < 4 && !reader.atEnd(); i++) {
            unsigned char value = 0;
            while (!reader.atEnd() && value == 0) {
                value = reader.get();
                value = value < 43 || value > 122 ? 0 : decodeTable[value - 43];
                if (value)
                    value = value == '$' ? 0 : value - 61;
            }
            if (!reader.atEnd()) {
                length++;
                if (value)
                    in[i] = value - 1;
            } else {
                in[i] = 0;
            }
        }
        if (length) {
            decodeBlock(in, out);
            target.write((const char *)out, length - 1);
        }
    }
}
