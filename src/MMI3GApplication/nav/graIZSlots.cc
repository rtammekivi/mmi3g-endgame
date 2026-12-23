/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
struct SGraIZSlot {
    int m_id;
    int m_direction;
    int m_8;
    unsigned short m_number;
    unsigned short m_index;
    char m_16[324];
};

struct SGraIZSlots {
    enum { Count = 8 };
    const SGraIZSlot *slot(unsigned int index) const { return &m_slots[index]; }

    SGraIZSlot m_slots[Count];
};

struct SGraIZListItem {
    int m_id;
    int m_direction;
    char m_8[28];
};

struct SGraIZList {
    char m_0[140];
    SGraIZListItem m_items[8];
};

int findSlot(const SGraIZSlots *slots, unsigned short number, const SGraIZList *list) __asm__("FUN_08f30260");
int findSlot(const SGraIZSlots *slots, unsigned short number, const SGraIZList *list)
{
    int found = -1;
    for (unsigned short i = 0; i < SGraIZSlots::Count; i++) {
        const SGraIZSlot *slot = slots->slot(i);
        if (slot->m_number == number) {
            unsigned short index = slot->m_index;
            if (list->m_items[index].m_id == slot->m_id && list->m_items[index].m_direction == slot->m_direction)
                found = index;
            break;
        }
    }
    return found;
}
