/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: div=0x0804cd74 */
#include "navSignPosts.h"

struct SSortItem {
    int m_0[4];
};

typedef int (*CompareItems)(const SSortItem *left, const SSortItem *right);

struct CSortableList {
    virtual void v0();
    virtual void v1();
    virtual void swap(int left, int right);
    SSortItem m_items[1];
};

void sortItems(CSortableList *list, int first, int last, CompareItems compare) __asm__("FUN_082c0e78");

void sortItems(CSortableList *list, int first, int last, CompareItems compare)
{
    if (first <= last) {
        int left = first;
        int right = last;
        SSortItem *pivot = &list->m_items[div(first + last, 2).quot];
        do {
            while (compare(&list->m_items[left], pivot) < 0)
                left++;
            while (compare(pivot, &list->m_items[right]) < 0)
                right--;
            if (left <= right) {
                list->swap(left, right);
                left++;
                right--;
            }
        } while (left <= right);
        if (first < right)
            sortItems(list, first, right, compare);
        if (left < last)
            sortItems(list, left, last, compare);
    }
}
