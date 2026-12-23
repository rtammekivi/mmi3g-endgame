/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
#include "MOSTStream.h"

class ITextFormatter {
public:
    virtual void v0();
    virtual int append(const char *text);
    virtual void v8();
    virtual void v12();
    virtual void v16();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v32();
    virtual void v36();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void clear();
};

extern "C" void *memcpy(void *to, const void *from, unsigned int size);
extern "C" void *memset(void *target, int value, unsigned int size);
void initBlock(SMostBlock *block, const char *data, unsigned int length) __asm__("FUN_08e9d26c");
int assignBlock(SMostBlock *block, const SMostBlock *other) __asm__("FUN_08e9e9a8");
int formatBlock(ITextFormatter *formatter, const SMostBlock *block) __asm__("FUN_08ea1580");
int parseBlock(SMostBlock *block, const char *text) __asm__("FUN_08ea1670");

extern const char text0xText[] __asm__("s_0987f0fc");

int formatBlock(ITextFormatter *formatter, const SMostBlock *block)
{
    int result = 1;
    char text[128];
    memcpy(text, text0xText, 3);
    memset(text + 3, 0, sizeof(text) - 3);
    if (block->m_length > 61) {
        result = 0;
    } else {
        memset(text + 2, 0, sizeof(text) - 2);
        formatter->clear();
        for (int i = 0; i < block->m_length * 2; i++) {
            char digit;
            if (!(i % 2))
                digit = (unsigned char)block->m_data[i / 2] >> 4;
            else
                digit = block->m_data[i / 2] & 15;
            if (digit >= 10 && digit <= 15)
                digit += 'A' - 10;
            else if (digit >= 0 && digit <= 9)
                digit += '0';
            text[i + 2] = digit;
        }
        formatter->append(text);
    }
    return result;
}

int parseBlock(SMostBlock *block, const char *text)
{
    int result = 1;
    unsigned short length = 0;
    char data[128];
    if (text[0] != '0' && text[1] != 'x') {
        result = 0;
    } else {
        for (unsigned short i = 2; __builtin_expect(text[i] && i <= 127, 1); i++) {
            unsigned char digit = text[i];
            if (digit >= 'A' && digit <= 'F')
                digit -= 'A' - 10;
            else if (digit >= '0' && digit <= '9')
                digit -= '0';
            else
                result = 0;
            if (!(i % 2)) {
                data[i / 2 - 1] = (unsigned char)(digit << 4);
                length++;
            } else {
                data[i / 2 - 1] += digit;
            }
        }
        SMostBlock value;
        initBlock(&value, data, length);
        assignBlock(block, &value);
    }
    return result;
}
