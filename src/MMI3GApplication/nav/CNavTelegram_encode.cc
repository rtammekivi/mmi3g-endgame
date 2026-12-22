/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "CNavTelegram.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

int CNavTextTelegram::encode()
{
    begin();
    put(1, 3);
    if (putText(m_text, m_length))
        return finish();
    finish();
    return 0;
}

int CNavOptionsTelegram::encode()
{
    begin();
    if (m_options->m_number) {
        put(0, 4);
        put(m_options->m_number, 16);
    }
    if (m_options->m_kind) {
        put(1, 4);
        put(m_options->m_kind, 8);
    }
    if (m_options->m_class) {
        put(2, 4);
        put(m_options->m_class, 8);
    }
    if (m_options->m_level) {
        put(3, 4);
        put(m_options->m_level, 8);
    }
    put(4, 4);
    for (int i = 0; i <= 4; i++)
        put(m_options->m_values[i], 8);
    return finish();
}

int CNavManeuverTelegram::encode()
{
    begin();
    putPair(0, 4, 1, 1);
    if (m_fields->m_0) {
        put(1, 4);
        put(m_fields->m_0, 8);
    }
    if (m_fields->m_1) {
        put(2, 4);
        put(m_fields->m_1, 8);
    }
    if (m_fields->m_2) {
        put(3, 4);
        put(m_fields->m_2, 8);
    }
    if (m_fields->m_3) {
        put(4, 4);
        put(m_fields->m_3, 8);
    }
    if (m_fields->m_4) {
        put(5, 4);
        put(m_fields->m_4, 8);
    }
    put(6, 4);
    put(m_fields->m_5, 4);
    put(7, 4);
    put(m_fields->m_6, 8);
    if (m_fields->m_7) {
        put(8, 4);
        put(m_fields->m_7, 8);
    }
    if (m_fields->m_8) {
        put(9, 4);
        put(m_fields->m_8, 8);
    }
    if (m_fields->m_9) {
        put(10, 4);
        put(m_fields->m_9, 8);
    }
    if (m_fields->m_10) {
        put(11, 4);
        put(m_fields->m_10, 8);
    }
    if (m_fields->m_12) {
        put(13, 4);
        put(m_fields->m_12, 16);
    }
    return finish();
}

static inline int flagOf(int value)
{
    if (value)
        return 1;
    return 0;
}

void CNavBlockTelegram::encode()
{
    const char *data = m_data;
    begin();
    switch (m_state) {
    case 0:
        m_stream.put(0, 2);
        m_stream.put(0, 2);
        m_stream.put(flagOf(m_isCompressed), 2);
        m_position = 0;
    case 1: {
        int size = m_size - m_position;
        if (size > 64) {
            size = 64;
            m_stream.put(1, 1);
            m_state = 1;
        } else {
            m_stream.put(-2, 1);
            m_state = 2;
            m_stream.put(size, 8);
        }
        for (int i = 0; i < size; i += 4) {
            int word;
            int count = 4;
            int bits = 32;
            if (i + 4 > size) {
                count = size % 4;
                bits = count * 8;
            }
            int offset = m_position + i;
            memcpy(&word, data + offset, count);
            m_stream.put(word, bits);
        }
        m_position += size;
        break;
    }
    default:
        m_state = 2;
    }
    finish();
}
