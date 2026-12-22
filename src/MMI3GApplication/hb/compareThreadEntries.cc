/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBThreadRawInfo {
    unsigned short m_id;
};

int compareThreadEntries(const CHBThreadRawInfo *a, const CHBThreadRawInfo *b) __asm__("FUN_0806c7f0");

int compareThreadEntries(const CHBThreadRawInfo *a, const CHBThreadRawInfo *b)
{
    int order = 0;
    int comparable = (a != 0) & (b != 0);
    if (comparable) {
        if (a->m_id < b->m_id)
            order = -1;
        else if (a->m_id > b->m_id)
            order = 1;
    }
    return order;
}
