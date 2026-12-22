/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

#include "xacEndian.h"

typedef struct {
    char m_reserved0[20];
    unsigned short m_kind;
    char m_reserved22[56 - 22];
    char m_number;
    char m_flags;
    char m_reserved58;
    char m_value;
    char m_reserved60[2];
    unsigned short m_id;
} SXacPointData;

typedef struct {
    unsigned short m_value : 8;
    unsigned short m_isLast : 1;
    unsigned short m_side : 2;
    unsigned short m_state : 2;
    unsigned short m_unused : 3;
    unsigned short m_reserved2;
    unsigned short m_id;
} SXacPointKey;

void xacGetPointKey(const SXacPointData *point, SXacPointKey *key) __asm__("FUN_08277f7c");

void xacGetPointKey(const SXacPointData *point, SXacPointKey *key)
{
    unsigned kind;
    if (!point)
        return;
    if (!key)
        return;
    kind = XAC_BE16(point->m_kind);
    key->m_side = (unsigned)point->m_flags >> 1;
    key->m_isLast = point->m_flags;
    key->m_value = point->m_value;
    key->m_state = 0;
    if (kind <= 2) {
        unsigned id = (unsigned char)(point->m_number << 1) << 2;
        key->m_id = id;
        id |= ((unsigned char)point->m_flags >> 5) & 7;
        key->m_id = id;
    } else {
        key->m_id = XAC_BE16(point->m_id);
    }
}
