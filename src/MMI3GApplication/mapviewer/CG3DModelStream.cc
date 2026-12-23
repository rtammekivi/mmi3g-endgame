/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN9CHBStringC1EPKcj=0x08078018 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_SIZED_CTOR
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CHBList.h"
#include "CHBString.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);

struct SGModelVector {
    SGModelVector(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}

    float m_x;
    float m_y;
    float m_z;
};

template <> const unsigned char &CHBList<unsigned char>::operator[](int index) const __asm__("FUN_08085ef4");
template <> unsigned char &CHBList<unsigned char>::operator[](int index) __asm__("FUN_08085ef4");
template <> void CHBList<unsigned char>::resize(int count, const unsigned char &fill) __asm__("FUN_08066840");
template <> unsigned &CHBList<unsigned>::operator[](int index) __asm__("FUN_0806baf8");
template <> void CHBList<unsigned>::resize(int count, const unsigned &fill) __asm__("FUN_0814b1e0");
template <> SGModelVector &CHBList<SGModelVector>::operator[](int index) __asm__("FUN_092a007c");
template <> void CHBList<SGModelVector>::resize(int count, const SGModelVector &fill) __asm__("FUN_092a707c");

class CG3DModelStream {
public:
    int isAtEnd() const __asm__("FUN_092ac090");
    void read(int size, void *to) __asm__("FUN_092ac10c");

private:
    int m_position;
    CHBList<unsigned char> m_bytes;
    const char *m_data;
    int m_size;
};

inline int smaller(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

int CG3DModelStream::isAtEnd() const
{
    if (m_data)
        return m_position == m_size;
    return m_position == m_bytes.m_count;
}

void CG3DModelStream::read(int size, void *to)
{
    if (to) {
        if (m_data) {
            int left = m_size - m_position;
            int count = smaller(size, left);
            memcpy(to, m_data + m_position, count);
            m_position += count;
        } else {
            int position = m_position;
            int left = m_bytes.m_count - position;
            int count = smaller(size, left);
            memcpy(to, &m_bytes[position], count);
            m_position += count;
        }
    }
}

CG3DModelStream &operator>>(CG3DModelStream &stream, int &value) __asm__("FUN_092a97fc");
CG3DModelStream &operator>>(CG3DModelStream &stream, unsigned &value) __asm__("FUN_092a976c");
CG3DModelStream &operator>>(CG3DModelStream &stream, SGModelVector &value) __asm__("FUN_092a9790");
CG3DModelStream &operator>>(CG3DModelStream &stream, unsigned char &value) __asm__("FUN_092a9820");
CG3DModelStream &operator>>(CG3DModelStream &stream, CHBString &value) __asm__("FUN_092ac184");
void readList(CG3DModelStream &stream, CHBList<unsigned char> &list) __asm__("FUN_092a9e28");
void readList(CG3DModelStream &stream, CHBList<unsigned> &list) __asm__("FUN_092a9e90");
void readList(CG3DModelStream &stream, CHBList<SGModelVector> &list) __asm__("FUN_092aa0a4");

CG3DModelStream &operator>>(CG3DModelStream &stream, CHBString &value)
{
    int length;
    stream >> length;
    char *text = new char[length];
    stream.read(length, text);
    value = CHBString(text, length);
    delete[] text;
    return stream;
}

void readList(CG3DModelStream &stream, CHBList<unsigned char> &list)
{
    int count;
    stream >> count;
    list.resize(count, 0);
    for (int i = 0; i < count; i++)
        stream >> list[i];
}

void readList(CG3DModelStream &stream, CHBList<unsigned> &list)
{
    int count;
    stream >> count;
    list.resize(count, 0);
    for (int i = 0; i < count; i++)
        stream >> list[i];
}

void readList(CG3DModelStream &stream, CHBList<SGModelVector> &list)
{
    int count;
    stream >> count;
    list.resize(count, SGModelVector(0, 0, 0));
    for (int i = 0; i < count; i++)
        stream >> list[i];
}
