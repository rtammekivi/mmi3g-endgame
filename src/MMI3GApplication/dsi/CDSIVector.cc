/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBTrace.h"
#include "CDSIVector.h"

extern const CHBTraceInfo s_encodeByteArray __asm__("d_09cf60ec");
extern const CHBTraceInfo s_encodeUnusedByteArray __asm__("d_09cf60f8");
extern const CHBTraceInfo s_encodeBool __asm__("d_09cf6110");
extern const CHBTraceInfo s_encodeInt8 __asm__("d_09cf611c");
extern const char s_encodeByteArrayGrow[] __asm__("s_095d5a78");
extern const char s_encodeUnusedByteArrayGrow[] __asm__("s_095d5a94");
extern const char s_encodeBoolGrow[] __asm__("s_095d5a64");
extern const char s_encodeInt8Grow[] __asm__("s_095d5a50");
extern const char s_vectorOpen[] __asm__("s_095d5ab4");
extern const char s_vectorNewline[] __asm__("s_095d5ac4");
extern const char s_vectorByte[] __asm__("s_095d5ac8");
extern const char s_vectorClose[] __asm__("s_095d5ad0");
extern const char s_file[] __asm__("s_095d58f8");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int copyBytes(void *dst, const void *src, int size) __asm__("FUN_08049910");
int fillBytes(void *dst, int value, int size) __asm__("FUN_0804b7cc");

void CDSIVector::encodeInt32(int value)
{
    if (m_pos > m_size - 4) {
        grow(4);
        if (g_dsiError.get() != -1)
            return;
        m_size += 4;
    }
    int pos = m_pos;
    m_data[pos++] = (unsigned)value >> 24;
    m_data[pos++] = value >> 16;
    m_data[pos++] = (unsigned)value >> 8;
    m_data[pos++] = value;
    m_pos = pos;
}

void CDSIVector::encodeInt8(signed char value)
{
    CHBTrace trace(&s_encodeInt8);
    if (m_pos > m_size - 1) {
        trace.info(s_encodeInt8Grow);
        grow(1);
        if (g_dsiError.get() != -1)
            return;
        m_size++;
    }
    m_data[m_pos++] = value;
}

void CDSIVector::encodeBool(bool value)
{
    CHBTrace trace(&s_encodeBool);
    trace.info(s_encodeBoolGrow);
    encodeInt8(value ? 1 : 0);
    if (g_dsiError.get() != -1)
        return;
}

void CDSIVector::encodeByteArray(const void *data, int size)
{
    CHBTrace trace(&s_encodeByteArray);
    if (m_pos > m_size - size) {
        trace.info(s_encodeByteArrayGrow);
        grow(size);
        if (g_dsiError.get() != -1)
            return;
        m_size += size;
    }
    copyBytes(m_data + m_pos, data, size);
    m_pos += size;
}

void CDSIVector::encodeUnusedByteArray(int size, int fill, int value)
{
    CHBTrace trace(&s_encodeUnusedByteArray);
    if (m_pos > m_size - size) {
        trace.info(s_encodeUnusedByteArrayGrow);
        grow(size);
        if (g_dsiError.get() != -1)
            return;
        m_size += size;
    }
    if (fill)
        fillBytes(m_data + m_pos, value, size);
    m_pos += size;
}

long long CDSIVector::getInt64(int pos) const
{
    if (pos > m_size - 8)
        hbAssertFailed(270, s_file);
    return (long long)m_data[pos] << 56 | (long long)m_data[pos + 1] << 48 | (long long)m_data[pos + 2] << 40 |
           (long long)m_data[pos + 3] << 32 | (long long)m_data[pos + 4] << 24 | (long long)m_data[pos + 5] << 16 |
           (long long)m_data[pos + 6] << 8 | (long long)m_data[pos + 7];
}

int CDSIVector::getInt32(int pos) const
{
    if (pos > m_size - 4)
        hbAssertFailed(253, s_file);
    return m_data[pos] << 24 | m_data[pos + 1] << 16 | m_data[pos + 2] << 8 | m_data[pos + 3];
}

void CDSIVector::encodeInt64(long long value)
{
    if (m_pos > m_size - 8) {
        grow(8);
        if (g_dsiError.get() != -1)
            return;
        m_size += 8;
    }
    int pos = m_pos;
    m_data[pos++] = value >> 56;
    m_data[pos++] = value >> 48;
    m_data[pos++] = value >> 40;
    m_data[pos++] = value >> 32;
    m_data[pos++] = value >> 24;
    m_data[pos++] = value >> 16;
    m_data[pos++] = value >> 8;
    m_data[pos++] = value;
    m_pos = pos;
}

CHBString CDSIVector::toString(bool brackets, bool newlines) const
{
    CHBString result;
    if (brackets)
        result.format(s_vectorOpen, pos());
    for (int i = 0; i < m_size; i++) {
        if (newlines && i == i / 26 * 26)
            result.append(s_vectorNewline);
        CHBString byte;
        byte.format(s_vectorByte, m_data[i]);
        result.append(byte);
    }
    if (brackets)
        result.append(CHBString(s_vectorClose));
    return result;
}

bool CDSIVector::isIncomplete() const
{
    const unsigned char *bytes = data();
    int size = pos();
    if (bytes[0] != 0x5a)
        return true;
    if (bytes[1] != 0x5a)
        return true;
    if (bytes[2] != 1)
        return true;
    if (bytes[size - 2] != 0xa5)
        return true;
    if (bytes[size - 1] != 0xa5)
        return true;
    return false;
}

void CDSIVector::encodeFloat(float value)
{
    CDSIFloat bits(value);
    encodeInt16(bits.high());
    if (g_dsiError.get() != -1)
        return;
    encodeInt16(bits.low());
    if (g_dsiError.get() != -1)
        return;
}
