/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strlen=0x0804cc08 */
#include "CNavTelegram.h"

extern "C" unsigned int strlen(const char *text);

int CNavNameTelegram::encode()
{
    begin();
    const char *name = m_name;
    if (name && putText(name, strlen(name)))
        return finish();
    finish();
    return 0;
}

int CNavBinaryTelegram::encode()
{
    begin();
    put(m_kind, 4);
    put(m_id, 32);
    put(m_size, 32);
    const int *words = (const int *)m_data;
    int wordCount = m_size / 4;
    int restCount = m_size % 4;
    int i;
    for (i = 0; i < wordCount; i++)
        put(*words++, 32);
    const signed char *rest = m_data + wordCount * 4;
    for (i = 0; i < restCount; i++)
        put(*rest++, 8);
    return finish();
}

int CNavDestinationTelegram::encode()
{
    begin();
    if (m_destination->m_type) {
        put(4, 5);
        put(m_destination->m_type, 8);
    }
    if (m_destination->m_options) {
        put(7, 5);
        put(m_destination->m_options, 32);
    }
    if (m_destination->m_valueCount) {
        put(5, 5);
        put(m_destination->m_valueCount, 8);
        for (int i = 0; i < m_destination->m_valueCount; i++) {
            put(6, 5);
            put(m_destination->m_values[i], 32);
        }
    }
    if (m_destination->m_flags) {
        put(18, 5);
        put(m_destination->m_flags, 32);
    }
    if (m_destination->m_id) {
        put(8, 5);
        put(m_destination->m_id, 32);
    }
    if (m_destination->m_reference) {
        put(9, 5);
        put(m_destination->m_reference, 32);
    }
    for (int j = 0; j < SNavDestination::MaxEntries; j++) {
        if (!m_destination->m_entries[j].m_kind)
            break;
        put(10, 5);
        put(m_destination->m_entries[j].m_kind, 16);
        if (m_destination->m_entries[j].m_detail) {
            put(11, 5);
            put(m_destination->m_entries[j].m_detail, 16);
        }
        if (m_destination->m_entries[j].m_kind == SNavDestinationEntry::Coordinates) {
            const SNavDestinationEntry *entry = &m_destination->m_entries[j];
            if (entry->m_place.m_country) {
                put(12, 5);
                put(entry->m_place.m_country, 16);
                put(13, 5);
                put(entry->m_place.m_longitude, 32);
                put(14, 5);
                put(entry->m_place.m_latitude, 32);
                put(15, 5);
                put(entry->m_place.m_street, 16);
                put(16, 5);
                put(entry->m_place.m_number, 16);
            }
        } else {
            put(17, 5);
            const char *text = m_destination->m_entries[j].m_text;
            putText(text, strlen(text));
        }
    }
    return finish();
}
