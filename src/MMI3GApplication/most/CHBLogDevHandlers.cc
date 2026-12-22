/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
#include "CHBLogFuncBase.h"

struct CHBHandlerCompare {
    int operator()(CHBEventHandler *const &a, CHBEventHandler *const &b) const { return a > b ? -1 : b > a ? 1 : 0; }
};

int handlerLowerBound(CHBEventHandler *const *data, int count, CHBEventHandler *const &handler,
    const CHBHandlerCompare &compare) __asm__("FUN_08c6e838");

int handlerLowerBound(CHBEventHandler *const *data, int count, CHBEventHandler *const &handler,
    const CHBHandlerCompare &compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int next = half;
        if (compare(data[first + half], handler) > 0) {
            next++;
            count -= next;
            first += next;
            next = count;
        }
        count = next;
    }
    return first;
}

int CHBLogDevHandlers::indexOf(CHBEventHandler *const &handler)
{
    int index = lowerBound(handler);
    if (index >= m_count || CHBHandlerCompare()(at(index), handler) != 0)
        index = -1;
    return index;
}

int CHBLogDevHandlers::insert(CHBEventHandler *const &handler)
{
    int inserted = 0;
    int index = lowerBound(handler);
    if (m_multi || index >= m_count || CHBHandlerCompare()(first(index), handler) != 0) {
        insertAt(index, 1, &handler);
        inserted = 1;
    }
    return inserted;
}
