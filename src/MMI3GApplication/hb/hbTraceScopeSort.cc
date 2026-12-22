/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CHBTraceScopeManager.h"

struct CHBTraceScopeOrder {
    int operator()(const CHBTraceScope *a, const CHBTraceScope *b) __asm__("FUN_0809af70");
};

void hbTraceScopeSort(CHBTraceScopeIndex &index, int first, int last, CHBTraceScopeOrder order) __asm__("FUN_0809b130");

void hbTraceScopeSort(CHBTraceScopeIndex &index, int first, int last, CHBTraceScopeOrder order)
{
    if (first == last)
        return;
    if (first < last) {
        int low = first;
        int high = last;
        int pivot = (first + last) >> 1;
        do {
            while (low != pivot && order(index.at(low), index.at(pivot)) < 0)
                low++;
            while (high != pivot && order(index.at(high), index.at(pivot)) > 0)
                high--;
            if (low < high) {
                if (order(index.at(low), index.at(high)) != 0) {
                    CHBTraceScope *scope = index.at(high);
                    index.at(high) = index.at(low);
                    index.at(low) = scope;
                    if (pivot == low)
                        pivot = high;
                    else if (pivot == high)
                        pivot = low;
                }
                low++;
                high--;
            }
        } while (low < high);
        if (low == high) {
            if (low != pivot && order(index.at(low), index.at(pivot)) > 0)
                high = low - 1;
            else
                low++;
        }
        if (high > first)
            hbTraceScopeSort(index, first, high, order);
        if (last > low)
            hbTraceScopeSort(index, low, last, order);
    } else {
        int low = last;
        int high = first;
        int pivot = (first + last) >> 1;
        do {
            while (low != pivot && order(index.at(low), index.at(pivot)) > 0)
                low++;
            while (high != pivot && order(index.at(high), index.at(pivot)) < 0)
                high--;
            if (low < high) {
                if (order(index.at(low), index.at(high)) != 0) {
                    CHBTraceScope *scope = index.at(high);
                    index.at(high) = index.at(low);
                    index.at(low) = scope;
                    if (pivot == low)
                        pivot = high;
                    else if (pivot == high)
                        pivot = low;
                }
                low++;
                high--;
            }
        } while (low < high);
        if (low == high) {
            if (low != pivot && order(index.at(low), index.at(pivot)) < 0)
                high = low - 1;
            else
                low++;
        }
        if (high > last)
            hbTraceScopeSort(index, high, last, order);
        if (first > low)
            hbTraceScopeSort(index, first, low, order);
    }
}
