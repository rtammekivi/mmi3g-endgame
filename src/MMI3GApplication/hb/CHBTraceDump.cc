/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN12CHBShortTextC1EPKcz=0x080797a8 _ZN12CHBShortTextD1Ev=0x08079692 memset=0x0804b7cc memcpy=0x08049910 strcat=0x0804a8ec */
#include "CHBString.h"

extern "C" void *memset(void *to, int value, unsigned size);
extern "C" char *strcat(char *text, const char *tail);
int hbFormat(char *text, unsigned size, const char *format, __builtin_va_list arguments) __asm__("FUN_08084ba0");

struct CHBTraceInfo;

class CHBTracer {
public:
    void write(int level, const char *text, const CHBTraceInfo *info) __asm__("FUN_0807a238");
};

CHBTracer *hbTracer() __asm__("FUN_0807a430");
extern const char arrayLength[] __asm__("s_093d54b8");
extern const char tenBytes[] __asm__("s_093d54cc");
extern const char byteAndSpace[] __asm__("s_093d5500");
extern const char lastByte[] __asm__("s_093d5508");

class CHBShortText {
public:
    CHBShortText(const char *format, ...);
    ~CHBShortText();
    const char *c_str() const __asm__("FUN_080796a0");

private:
    char m_text[4];
};

CHBShortText::CHBShortText(const char *format, ...)
{
    int formatted = 0;
    if (format) {
        __builtin_va_list arguments;
        __builtin_va_start(arguments, format);
        formatted = hbFormat(m_text, sizeof(m_text), format, arguments) != -1;
    }
    if (!formatted)
        m_text[0] = 0;
}

class CHBTrace {
public:
    int isEnabled(int level) __asm__("FUN_080796b0");
    void dump(const unsigned char *data, unsigned size) __asm__("FUN_08079834");

private:
    const CHBTraceInfo *const m_info;
};

void CHBTrace::dump(const unsigned char *data, unsigned size)
{
    if (isEnabled(64)) {
        int given = data != 0;
        int filled = size != 0;
        if (given & filled) {
            hbTracer()->write(64, CHBFormatString(arrayLength, size).c_str(), m_info);
            unsigned count;
            for (unsigned offset = 0; offset < size; offset += count) {
                count = size - offset;
                if (count > 9) {
                    count = 10;
                    hbTracer()->write(64, CHBFormatString(tenBytes, data[offset], data[offset + 1], data[offset + 2],
                                                          data[offset + 3], data[offset + 4], data[offset + 5],
                                                          data[offset + 6], data[offset + 7], data[offset + 8],
                                                          data[offset + 9]).c_str(), m_info);
                } else {
                    char line[31];
                    memset(line, 0, sizeof(line));
                    for (unsigned i = 0; i < count; i++) {
                        CHBShortText text(i < count - 1 ? byteAndSpace : lastByte, data[offset + i]);
                        strcat(line, text.c_str());
                    }
                    hbTracer()->write(64, line, m_info);
                }
            }
        }
    }
}

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual void vf8();
    virtual void vf12();
    virtual void vf16();
    virtual int write(const void *data, unsigned size);
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned &value) __asm__("FUN_0805e9f6");

class CHBMemoryStream {
public:
    const char *data() const __asm__("FUN_0807d964");
    unsigned size() const { return m_written; }

private:
    int m_0[4];
    unsigned m_written;
    unsigned m_read;
};

struct CHBTraceReply {
    int m_type;
    CHBMemoryStream m_payload;
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBTraceReply &reply) __asm__("FUN_08079ebc");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBTraceReply &reply)
{
    stream.write(&reply, 4);
    const CHBMemoryStream &payload = reply.m_payload;
    unsigned size = payload.size();
    stream << size;
    const char *data = payload.data();
    stream.write(data, size);
    return stream;
}
