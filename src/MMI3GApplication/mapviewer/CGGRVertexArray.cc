/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern "C" void *hbRealloc(void *memory, unsigned size) __asm__("FUN_0805e680");
extern "C" void hbFree(void *memory) __asm__("FUN_0805e7a0");
void hbSyslog(int code, int severity, const char *format, ...) __asm__("FUN_08082e60");
int hbPrintf(const char *format, ...) __asm__("FUN_08048fc4");

extern const char fileCGGRVertexArray[] __asm__("s_09a07e60");
extern const char textRealloc[] __asm__("s_09a07e1c");
extern const char textErrorReturned[] __asm__("s_09a07e3c");
extern const char textLine[] __asm__("s_09a07e74");

enum EGGRLinePattern { eLinePatternNone, eLinePatternStart, eLinePatternRepeated };

class CGGRTextureStart {
public:
    CGGRTextureStart(int value) : m_value(value) {}
    ~CGGRTextureStart() {}
    const float &value() const { return m_value; }

private:
    float m_value;
};

class CGGRVertexArray {
public:
    enum { VertexSize = 16, MinimumCapacity = 128 };

    void reserve() __asm__("FUN_092d965c");
    void addPoint(const float &x, const float &y, const float &z) __asm__("FUN_092d99a8");
    void addVertex(const float &x, const float &y, int components) __asm__("FUN_092d9a00");

private:
    void put(const float &value)
    {
        float *next = m_next++;
        *next = value;
    }

    float *m_begin;
    float *m_next;
    int m_capacity;
    int m_count;
};

void CGGRVertexArray::reserve()
{
    if (m_count >= m_capacity) {
        int capacity = m_capacity * 2;
        if (capacity < MinimumCapacity)
            capacity = MinimumCapacity;
        int used = m_next && m_begin ? m_next - m_begin : 0;
        float *memory = (float *)hbRealloc(m_begin, capacity * VertexSize);
        if (!memory) {
            hbFree(m_begin);
            m_count = 0;
            used = 0;
            CHBString text;
            text.format(textErrorReturned, fileCGGRVertexArray, 86, textRealloc);
            hbSyslog(0, 1, text.c_str());
            hbPrintf(textLine, text.c_str());
        }
        m_begin = memory;
        m_capacity = capacity;
        if (memory)
            m_next = memory + used;
    }
}

void CGGRVertexArray::addPoint(const float &x, const float &y, const float &z)
{
    m_count++;
    reserve();
    put(x);
    put(y);
    put(z);
}

void CGGRVertexArray::addVertex(const float &x, const float &y, int components)
{
    m_count++;
    reserve();
    put(x);
    put(y);
    if (components == 2) {
        put(x);
        put(y);
    } else if (components == 1) {
        put(CGGRTextureStart(0).value());
    }
}
