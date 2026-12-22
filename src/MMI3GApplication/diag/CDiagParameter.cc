/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 strcpy=0x08048cd0 strcat=0x0804a8ec sprintf=0x0804bf58 _ZN14CDiagByteOrderC1E14EDiagByteOrder=0x086f169c _ZN14CDiagParameterC1Eii=0x08fd5b1c _ZN14CDiagParameterC1EjPKh14EDiagOwnership=0x08fd5b84 */
#include "CDiagParameters.h"

extern char valueText[] __asm__("d_09d79f98");

extern const char sText4[] __asm__("d_0996f998");
extern const char sDiagParametersCpp[] __asm__("s_0996f9e4");
extern const char sText[] __asm__("d_0996f9f8");
extern const char sD[] __asm__("d_0996f9fc");
extern const char s0x02x[] __asm__("s_0996fa00");
extern const char s0x04x[] __asm__("s_0996fa08");
extern const char s0x06x[] __asm__("s_0996fa10");
extern const char s0x08x[] __asm__("s_0996fa18");
extern const char sText2[] __asm__("d_0996fa20");
extern const char sText3[] __asm__("d_0996fa24");
extern const char s0x02x2[] __asm__("s_0996fa28");
extern const char sText5[] __asm__("d_0996fa34");
extern const char sX[] __asm__("s_0996fa38");
extern const char sText6[] __asm__("s_0996fa40");

CDiagParameter::CDiagParameter(int value, int size)
    : m_type(DIAG_UINT32), m_value(value), m_size(0), m_data(0), m_shared(0), m_order(DIAG_LITTLE_ENDIAN)
{
    switch (size) {
    case 1:
        m_type = DIAG_UINT8;
        break;
    case 2:
        m_type = DIAG_UINT16;
        break;
    case 3:
        m_type = DIAG_UINT24;
        break;
    case 4:
        m_type = DIAG_UINT32;
        break;
    default:
        m_type = DIAG_INVALID;
        break;
    }
}

CDiagParameter::CDiagParameter(size_t size, const unsigned char *data, EDiagOwnership ownership)
    : m_type(ownership ? DIAG_BYTE_ARRAY : DIAG_UINT8_PTR), m_value(0), m_size(size), m_data(0), m_shared(0),
      m_order(DIAG_LITTLE_ENDIAN)
{
    if (ownership == DIAG_COPY_DATA) {
        if (m_size) {
            if (!data)
                hbAssertFailed(153, sDiagParametersCpp);
            else {
                m_data = new unsigned char[m_size];
                memcpy(m_data, data, m_size);
            }
        }
    } else
        m_shared = data;
}

CDiagParameter &CDiagParameter::operator=(const CDiagParameter &other)
{
    if (&other != this) {
        if (m_data)
            delete[] m_data;
        m_type = other.m_type;
        m_value = other.m_value;
        m_size = other.m_size;
        m_shared = other.m_shared;
        if (other.m_data && m_size) {
            m_data = new unsigned char[m_size];
            memcpy(m_data, other.m_data, m_size);
        } else
            m_data = 0;
        m_order = other.m_order;
    }
    return *this;
}

int CDiagParameter::size() const
{
    switch (m_type) {
    case DIAG_INVALID:
        return 0;
    case DIAG_INT8:
        return 1;
    case DIAG_UINT8:
        return 1;
    case DIAG_INT16:
        return 2;
    case DIAG_UINT16:
        return 2;
    case DIAG_UINT24:
        return 3;
    case DIAG_INT32:
        return 4;
    case DIAG_UINT32:
        return 4;
    case DIAG_BYTE_ARRAY:
        return m_size;
    case DIAG_UINT8_PTR:
        return m_size;
    default:
        return 0;
    }
}

unsigned char *CDiagParameter::serialize(unsigned char *to, const CDiagByteOrder &order) const
{
    unsigned size = 0;
    if (!to)
        return 0;
    switch (m_type) {
    case DIAG_INT8:
        size = 1;
        *to = int8();
        break;
    case DIAG_UINT8:
        size = 1;
        *to = uint8();
        break;
    case DIAG_INT16: {
        size = 2;
        short value = int16();
        memcpy(to, &value, 2);
        break;
    }
    case DIAG_UINT16: {
        size = 2;
        unsigned short value = uint16();
        memcpy(to, &value, 2);
        break;
    }
    case DIAG_INT32: {
        size = 4;
        int value = int32();
        memcpy(to, &value, 4);
        break;
    }
    case DIAG_UINT24: {
        size = 3;
        unsigned value = uint32();
        if (to)
            memcpy(to, &value, 3);
        break;
    }
    case DIAG_UINT32: {
        size = 4;
        unsigned value = uint32();
        memcpy(to, &value, 4);
        break;
    }
    case DIAG_BYTE_ARRAY:
        memcpy(to, m_data, m_size);
        size = m_size;
        break;
    case DIAG_UINT8_PTR:
        if (!m_shared)
            hbAssertFailed(325, sDiagParametersCpp);
        else {
            memcpy(to, m_shared, m_size);
            size = m_size;
        }
        break;
    }
    if (size > 1 && m_type != DIAG_BYTE_ARRAY && m_type != DIAG_UINT8_PTR) {
        if ((order.get() == DIAG_BIG_ENDIAN && hostByteOrder() != DIAG_BIG_ENDIAN)
            || (order.get() == DIAG_LITTLE_ENDIAN && hostByteOrder() == DIAG_BIG_ENDIAN)) {
            char byte;
            unsigned char *last = to + size - 1;
            byte = *to;
            *to = *last;
            *last = byte;
            if (size == 4) {
                byte = to[1];
                to[1] = to[2];
                to[2] = byte;
            }
        }
    }
    return to + size;
}

const char *CDiagParameter::toString() const
{
    char item[16];
    strcpy(valueText, sText);
    switch (m_type) {
    case DIAG_INT8:
        sprintf(valueText, sD, m_value);
        break;
    case DIAG_UINT8:
        sprintf(valueText, s0x02x, m_value);
        break;
    case DIAG_INT16:
        sprintf(valueText, sD, m_value);
        break;
    case DIAG_UINT16:
        sprintf(valueText, s0x04x, m_value);
        break;
    case DIAG_UINT24:
        sprintf(valueText, s0x06x, m_value);
        break;
    case DIAG_INT32:
        sprintf(valueText, sD, m_value);
        break;
    case DIAG_UINT32:
        sprintf(valueText, s0x08x, m_value);
        break;
    case DIAG_BYTE_ARRAY:
        if (m_data) {
            sprintf(valueText, sText2);
            for (int i = 0; i < (int)m_size; i++) {
                sprintf(item, s0x02x2, i > 0 ? sText3 : sText4, m_data[i]);
                strcat(valueText, item);
            }
            strcat(valueText, sText5);
        }
        break;
    case DIAG_UINT8_PTR:
        if (!m_shared)
            hbAssertFailed(410, sDiagParametersCpp);
        else {
            int count;
            if (m_size < 100)
                count = m_size;
            else
                count = 100;
            sprintf(item, sX, m_size);
            strcat(valueText, item);
            strcat(valueText, sText2);
            for (int i = 0; i < count; i++) {
                sprintf(item, s0x02x2, i > 0 ? sText3 : sText4, m_shared[i]);
                strcat(valueText, item);
            }
            if ((int)m_size > count)
                strcat(valueText, sText6);
            strcat(valueText, sText5);
        }
        break;
    }
    return valueText;
}

int CDiagParameter::skip(int count)
{
    int skipped;
    if (m_type != DIAG_UINT8_PTR)
        return 0;
    if (m_shared) {
        skipped = 0;
        if (count > 0) {
            if (m_size > (unsigned)count) {
                m_shared += count;
                m_size -= count;
                skipped = count;
            } else {
                m_shared += m_size - 1;
                skipped = m_size - 1;
                m_size = 1;
            }
        } else if (count < 0) {
            if (m_size > (unsigned)absValue(count)) {
                m_size -= absValue(count);
                skipped = count;
            } else {
                skipped = m_size - 1;
                skipped = -skipped;
                m_size = 1;
            }
        }
    } else {
        hbAssertFailed(442, sDiagParametersCpp);
        return 0;
    }
    return skipped;
}
