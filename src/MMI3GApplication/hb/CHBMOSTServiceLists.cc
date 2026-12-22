/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CHBMOSTServiceRegistry.h"

int hbLowerBoundByte(const unsigned char *first, int count, const unsigned char &value, const CHBByteOrder &order) __asm__("FUN_080860dc");

struct CHBMOSTRequestOrder {
    int compare(const int &a, const int &b) const __asm__("FUN_08085aa0");
};

int hbLowerBoundRequest(const int *first, int count, const int &value, const CHBMOSTRequestOrder &order) __asm__("FUN_080866cc");
int hbLowerBoundNodeState(const CHBMOSTNodeState *first, int count, const CHBMOSTNodeState &value, const CHBMOSTNodeStateOrder &order) __asm__("FUN_080867d8");

int hbLowerBoundByte(const unsigned char *first, int count, const unsigned char &value, const CHBByteOrder &order)
{
    int low = 0;
    while (count > 0) {
        int half = count / 2;
        int next = half;
        if (order.compare(first[low + half], value) > 0) {
            next++;
            count -= next;
            low += next;
            next = count;
        }
        count = next;
    }
    return low;
}

bool CHBSortedByteList::insert(const unsigned char &value)
{
    bool inserted = false;
    int position = find(value);
    if (m_allowDuplicates || position >= m_count || m_order.compare(at(position), value) != 0) {
        insertAt(position, 1, &value);
        inserted = true;
    }
    return inserted;
}

int hbLowerBoundRequest(const int *first, int count, const int &value, const CHBMOSTRequestOrder &order)
{
    int low = 0;
    while (count > 0) {
        int half = count / 2;
        int next = half;
        if (order.compare(first[low + half], value) > 0) {
            next++;
            count -= next;
            low += next;
            next = count;
        }
        count = next;
    }
    return low;
}

int hbLowerBoundNodeState(const CHBMOSTNodeState *first, int count, const CHBMOSTNodeState &value, const CHBMOSTNodeStateOrder &order)
{
    int low = 0;
    while (count > 0) {
        int half = count / 2;
        int next = half;
        if (order.compare(first[low + half], value) > 0) {
            next++;
            count -= next;
            low += next;
            next = count;
        }
        count = next;
    }
    return low;
}
