/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
#include "navSignPosts.h"

struct SSignPostField {
    int m_kind;
    SSignPostField *m_next;
    char m_text[1];
};

struct SRoadClassEntry {
    int m_0[7];
    unsigned char m_roadClass;
};

struct CRoadClassRef {
    SRoadClassEntry *m_entry;
};

int groupedRoadClass(CRoadClassRef *self) __asm__("FUN_082c2f3c");
int fieldPlacement(const SSignPostField *const field) __asm__("FUN_082c3534");
int fieldOrder(const SSignPostField *field) __asm__("FUN_082c3578");

int groupedRoadClass(CRoadClassRef *self)
{
    int roadClass = self->m_entry->m_roadClass;
    if (roadClass >= 14 && roadClass <= 16)
        roadClass = 13;
    else if (roadClass >= 23 && roadClass <= 73)
        roadClass = 22;
    else if (roadClass >= 114 && roadClass <= 126)
        roadClass = 78;
    return roadClass;
}

int fieldPlacement(const SSignPostField *const field)
{
    switch (field->m_kind) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 8:
        if (field->m_text[0] == 'b')
            return 2;
        return field->m_text[0] == 't' ? 3 : 4;
    default:
        return 99;
    }
}

int fieldOrder(const SSignPostField *field)
{
    switch (field->m_kind) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    default:
        return 99;
    }
}
