/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 */
#include "CSwdlSortedStrings.h"

void CSwdlSortedStrings::sort(int from, int to, Compare compare)
{
    if (from == to)
        return;
    if (from < to) {
        int left = from;
        int right = to;
        int pivot = (from + to) >> 1;
        do {
            while (left != pivot && compare((*this)[left], (*this)[pivot]) < 0)
                left++;
            while (right != pivot && compare((*this)[right], (*this)[pivot]) > 0)
                right--;
            if (left < right) {
                if (compare((*this)[left], (*this)[right])) {
                    CSwdlString value = (*this)[right];
                    (*this)[right] = (*this)[left];
                    (*this)[left] = value;
                    if (pivot == left)
                        pivot = right;
                    else if (pivot == right)
                        pivot = left;
                }
                left++;
                right--;
            }
        } while (left < right);
        if (left == right) {
            if (left != pivot && compare((*this)[left], (*this)[pivot]) > 0)
                right = left - 1;
            else
                left++;
        }
        if (right > from)
            sort(from, right, compare);
        if (to > left)
            sort(left, to, compare);
    } else {
        int left = to;
        int right = from;
        int pivot = (from + to) >> 1;
        do {
            while (left != pivot && compare((*this)[left], (*this)[pivot]) > 0)
                left++;
            while (right != pivot && compare((*this)[right], (*this)[pivot]) < 0)
                right--;
            if (left < right) {
                if (compare((*this)[left], (*this)[right])) {
                    CSwdlString value = (*this)[right];
                    (*this)[right] = (*this)[left];
                    (*this)[left] = value;
                    if (pivot == left)
                        pivot = right;
                    else if (pivot == right)
                        pivot = left;
                }
                left++;
                right--;
            }
        } while (left < right);
        if (left == right) {
            if (left != pivot && compare((*this)[left], (*this)[pivot]) < 0)
                right = left - 1;
            else
                left++;
        }
        if (right > to)
            sort(right, to, compare);
        if (from > left)
            sort(from, left, compare);
    }
}
